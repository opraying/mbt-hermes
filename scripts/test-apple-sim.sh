#!/usr/bin/env bash
# Cross-compile MoonBit packages (`HermesRuntime`, `HostSession`) for an Apple
# Simulator slice (`ios-sim`, `visionos-sim`, `watchos-sim`) and execute their
# native test binaries inside a booted Simulator via `xcrun simctl spawn`.
#
# Usage:
#   ./scripts/test-apple-sim.sh [HermesRuntime HostSession ...]
#   HERMES_TARGET=visionos-sim ./scripts/test-apple-sim.sh
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
cd "${REPO_ROOT}"

if [[ $# -eq 0 ]]; then
  PKGS=("opraying/hermes/HermesRuntime" "opraying/hermes/HostSession")
else
  PKGS=()
  for p in "$@"; do
    p="${p#opraying/hermes/}"
    p="${p#hermes/}"
    PKGS+=("opraying/hermes/${p}")
  done
fi

SIM_TARGET="${HERMES_TARGET:-ios-sim}"
case "${SIM_TARGET}" in
  ios-sim|iphonesimulator)
    SIM_TARGET="ios-sim"; SIM_OS="iOS"; SIM_PREFER="iPhone"; SIM_PLATFORM="7|IOSSIMULATOR" ;;
  watchos-sim|watchsimulator)
    SIM_TARGET="watchos-sim"; SIM_OS="watchOS"; SIM_PREFER="Apple Watch"; SIM_PLATFORM="9|WATCHOSSIMULATOR" ;;
  visionos-sim|xrsimulator)
    SIM_TARGET="visionos-sim"; SIM_OS="xrOS"; SIM_PREFER="Apple Vision"; SIM_PLATFORM="12|XROS_SIMULATOR|VISIONOSSIMULATOR" ;;
  *)
    echo "error: test-apple-sim.sh: unsupported HERMES_TARGET='${SIM_TARGET}' (want ios-sim|watchos-sim|visionos-sim)" >&2
    exit 1 ;;
esac

DBG_SUFFIX=""
if [[ "${HERMES_DEBUGGER:-0}" == "1" ]]; then
  DBG_SUFFIX="-dbg"
fi
TARGET_DIR="_build/${SIM_TARGET}${DBG_SUFFIX}"
export HERMES_TARGET="${SIM_TARGET}"
export MOON_CC="${REPO_ROOT}/scripts/apple-cc/cc"
export MOON_AR="${REPO_ROOT}/scripts/apple-cc/ar"

resolve_sim_udid() {
  if [[ -n "${HERMES_SIM_UDID:-}" ]]; then
    echo "${HERMES_SIM_UDID}"
    return 0
  fi
  python3 - "${SIM_OS}" "${SIM_PREFER}" <<'PY'
import json, subprocess, sys

os_name, prefer = sys.argv[1], sys.argv[2]
key = f"SimRuntime.{os_name}-"

def run_json(*args):
    return json.loads(subprocess.check_output(["xcrun", "simctl", "list", *args, "-j"]))

data = run_json("devices", "available")
booted, preferred, other = [], [], []
for runtime, devs in data.get("devices", {}).items():
    if key not in runtime:
        continue
    for d in devs:
        if not d.get("isAvailable", False):
            continue
        if d.get("state", "") == "Booted":
            booted.append(d["udid"])
        elif prefer in d.get("name", ""):
            preferred.append(d["udid"])
        else:
            other.append(d["udid"])

def boot(udid):
    subprocess.check_call(["xcrun", "simctl", "boot", udid])
    subprocess.call(["xcrun", "simctl", "bootstatus", udid], stdout=subprocess.DEVNULL)
    return udid

if booted:
    print(booted[0])
elif preferred or other:
    print(boot((preferred or other)[0]))
else:
    runtimes = [
        r for r in run_json("runtimes").get("runtimes", [])
        if r.get("isAvailable") and key in r.get("identifier", "")
    ]
    if not runtimes:
        sys.exit(f"error: no {os_name} Simulator runtime installed")
    rt = sorted(runtimes, key=lambda r: [int(x) for x in r.get("version", "0").split(".") if x.isdigit()])[-1]
    types = rt.get("supportedDeviceTypes", [])
    pick = next((t for t in types if prefer in t.get("name", "")), types[0] if types else None)
    if pick is None:
        sys.exit(f"error: runtime {rt['identifier']} lists no device types")
    udid = subprocess.check_output([
        "xcrun", "simctl", "create", f"hermes {pick['name']}", pick["identifier"], rt["identifier"],
    ], text=True).strip()
    print(boot(udid))
PY
}

SIM_UDID="$(resolve_sim_udid)"
echo "${SIM_TARGET}: using Simulator UDID=${SIM_UDID}"

TOTAL_PASS=0
TOTAL_FAIL=0

for pkg in "${PKGS[@]}"; do
  rel_pkg="${pkg#opraying/hermes/}"
  echo "==> Building ${pkg} for ${SIM_TARGET} (${TARGET_DIR})"
  moon test --build-only -p "${pkg}" --target native --target-dir "${TARGET_DIR}"

  pkg_test_dir="${REPO_ROOT}/${TARGET_DIR}/native/debug/test/${pkg}"
  if [[ ! -d "${pkg_test_dir}" ]]; then
    pkg_test_dir="${REPO_ROOT}/${TARGET_DIR}/native/debug/test/${rel_pkg}"
  fi
  for kind in internal whitebox blackbox; do
    driver="${pkg_test_dir}/__generated_driver_for_${kind}_test.mbt"
    exe="${pkg_test_dir}/${rel_pkg}.${kind}_test.exe"
    if [[ ! -f "${driver}" || ! -x "${exe}" ]]; then
      continue
    fi
    if ! otool -l "${exe}" | grep -Eq "platform (${SIM_PLATFORM})\$"; then
      echo "error: ${exe} is not a ${SIM_TARGET} Mach-O binary (expected ${SIM_PLATFORM})" >&2
      exit 1
    fi
    spec_and_names="$(python3 - "${driver}" <<'PY'
import json, re, sys
text = open(sys.argv[1], encoding="utf-8").read()
file_entries = {}
keys = list(re.finditer(r'"([^"]+\.mbt)"\s*:\s*\{', text))
for i, m in enumerate(keys):
    fname = m.group(1)
    body = text[m.end(): keys[i + 1].start() if i + 1 < len(keys) else len(text)]
    items = re.findall(r'(\d+)\s*:\s*\([^,]+,\s*\["((?:\\.|[^"\\])*)"\]\)', body)
    if items:
        bucket = file_entries.setdefault(fname, {})
        for idx_s, tname in items:
            bucket[int(idx_s)] = bytes(tname, "utf-8").decode("unicode_escape")
specs = []
meta = {}
for fname, bucket in file_entries.items():
    count = max(bucket.keys()) + 1
    specs.append(f"{fname}:0-{count}")
    meta[fname] = {str(k): v for k, v in bucket.items()}
print(json.dumps({"spec": "/".join(specs), "meta": meta}))
PY
)"
    spec="$(python3 -c 'import json,sys; print(json.loads(sys.argv[1])["spec"])' "${spec_and_names}")"
    if [[ -z "${spec}" ]]; then
      continue
    fi
    set +e
    err_file="$(mktemp)"
    raw_out="$(xcrun simctl spawn "${SIM_UDID}" "${exe}" "${spec}" 2>"${err_file}")"
    rc=$?
    if [[ "${rc}" != 0 ]]; then
      raw_out="${raw_out}
$(cat "${err_file}")"
    fi
    rm -f "${err_file}"
    set -e
    summary="$(python3 - "${pkg}" "${rc}" "${spec_and_names}" "${raw_out}" <<'PY'
import json, re, sys
pkg, rc, meta, raw = sys.argv[1], int(sys.argv[2]), json.loads(sys.argv[3])["meta"], sys.argv[4]
blocks = re.findall(
    r"----- BEGIN MOON TEST RESULT -----\r?\n(.*?)\r?\n----- END MOON TEST RESULT -----",
    raw,
    re.S,
)
passed = 0
failed = 0
for b in blocks:
    try:
        obj = json.loads(b)
    except ValueError:
        print(f"[{pkg}] unparsable result block:\n{b}")
        failed += 1
        continue
    if obj.get("type") != "result":
        continue
    fname = obj.get("file", "")
    idx = str(obj.get("index", ""))
    msg = obj.get("message", "")
    tname = meta.get(fname, {}).get(idx, f"#{idx}")
    if msg == "" or msg == "skipped test":
        print(f"[{pkg}] test {fname}:{idx} (\"{tname}\") ok")
        passed += 1
    else:
        print(f"[{pkg}] test {fname}:{idx} (\"{tname}\") FAILED:\n{msg}")
        failed += 1
if rc != 0:
    print(f"[{pkg}] process exited with code {rc}:\n{raw}")
    if failed == 0:
        failed = 1
print(f"__SUMMARY__ {passed} {failed}")
PY
)"
    echo "${summary}" | grep -v '^__SUMMARY__ ' || true
    counts="$(echo "${summary}" | awk '/^__SUMMARY__ / { print $2, $3 }')"
    p_cnt="${counts%% *}"
    f_cnt="${counts##* }"
    TOTAL_PASS=$((TOTAL_PASS + p_cnt))
    TOTAL_FAIL=$((TOTAL_FAIL + f_cnt))
  done
done

echo "${SIM_TARGET} total: passed=${TOTAL_PASS} failed=${TOTAL_FAIL}"
if [[ "${TOTAL_FAIL}" -ne 0 ]]; then
  exit 1
fi
