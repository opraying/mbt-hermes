#!/usr/bin/env bash
# API freeze helper. Compares every package's public interface
# (`<Pkg>/pkg.generated.mbti`, written by moon check / moon info) against a
# saved baseline.
#
#   scripts/api-snapshot.sh save [DIR]   # copy current .mbti files to DIR
#   scripts/api-snapshot.sh diff [DIR]   # report removed (breaking) / added lines
# DIR defaults to $API_BASELINE_DIR, else the newest baseline directory under
# <workspace>/mbt-platforms/api-baselines/hermes (for <workspace>/github/mbt-hermes).
set -euo pipefail
cd "$(dirname "$0")/.."
resolve_latest_baseline() {
  local root="$1"
  [[ -d "$root" ]] || return 1
  local latest=""
  latest="$(find "$root" -mindepth 1 -maxdepth 1 -type d -exec basename {} \; | sort -t. -k1,1n -k2,2n -k3,3n | tail -n 1)"
  [[ -n "$latest" ]] || return 1
  printf '%s/%s\n' "$root" "$latest"
}
default_dir="${API_BASELINE_DIR:-}"
if [[ -z "$default_dir" ]]; then
  base_root="$(cd ../.. && pwd)/mbt-platforms/api-baselines/hermes"
  if ! default_dir="$(resolve_latest_baseline "$base_root")"; then
    common_dir="$(git rev-parse --path-format=absolute --git-common-dir 2>/dev/null || true)"
    primary_root="${common_dir%/.git}"
    if [[ -n "$primary_root" ]]; then
      alt_root="$(cd "$primary_root/../.." && pwd)/mbt-platforms/api-baselines/hermes"
      default_dir="$(resolve_latest_baseline "$alt_root" || printf '%s\n' "$base_root")"
    else
      default_dir="$base_root"
    fi
  fi
fi
cmd="${1:-}"; dir="${2:-$default_dir}"

pkgs() {
  for p in HermesRuntime HostSession NapiAddon; do
    [[ -f "$p/pkg.generated.mbti" ]] && echo "$p"
  done
}

ensure_mbti() {
  local missing=0
  for p in HermesRuntime HostSession NapiAddon; do
    if [[ ! -f "$p/pkg.generated.mbti" ]]; then
      missing=1
      break
    fi
  done
  if [[ "$missing" -eq 1 ]]; then
    moon info --target native >/dev/null
  fi
}

case "$cmd" in
  save)
    ensure_mbti
    rm -rf "$dir"; mkdir -p "$dir"
    n=0
    for p in $(pkgs); do
      cp "$p/pkg.generated.mbti" "$dir/$p.mbti"
      n=$((n + 1))
    done
    git rev-parse HEAD > "$dir/REVISION" 2>/dev/null || true
    echo "saved $n package interfaces to $dir"
    ;;
  diff)
    [[ -d "$dir" ]] || { echo "no baseline at $dir (run: $0 save)" >&2; exit 2; }
    ensure_mbti
    broke="$(mktemp)"; rm -f "$broke"; trap 'rm -f "$broke"' EXIT
    for p in $(pkgs) $(cd "$dir" && ls *.mbti 2>/dev/null | sed 's/\.mbti$//'); do echo "$p"; done | sort -u |
    while read -r p; do
      old="$dir/$p.mbti"; new="$p/pkg.generated.mbti"
      if [[ ! -f "$new" ]]; then echo "REMOVED package $p"; echo 1 > "$broke"; continue; fi
      if [[ ! -f "$old" ]]; then echo "added package $p"; continue; fi
      rm_lines="$(comm -23 <(sort -u "$old") <(sort -u "$new") | grep -v '^\s*$' || true)"
      add_n="$(comm -13 <(sort -u "$old") <(sort -u "$new") | grep -vc '^\s*$' || true)"
      rm_n="$(printf '%s' "$rm_lines" | grep -c . || true)"
      if [[ "$rm_n" != 0 ]]; then
        echo "BREAKING $p: -$rm_n +$add_n"; printf '%s\n' "$rm_lines" | head -20 | sed 's/^/  - /'
        echo 1 > "$broke"
      elif [[ "$add_n" != 0 ]]; then
        echo "additive $p: +$add_n"
      fi
    done
    if [[ -f "$broke" ]]; then exit 1; fi
    echo "no breaking API changes"
    ;;
  *) echo "usage: $0 save|diff [DIR]" >&2; exit 2 ;;
esac
