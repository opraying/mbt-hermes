///|
test "SourceMap v3 VLQ parser Indexed sections x_facebook_sources and live hermesc .hbc.map symbolication" {
  // 1. Direct Base64-VLQ segment decoding (zero, positive, negative, multi-continuation)
  assert_eq(decode_vlq_segment("AAAA"), [0, 0, 0, 0])
  assert_eq(decode_vlq_segment("IAFY"), [4, 0, -2, 12])
  assert_eq(decode_vlq_segment("EATX"), [2, 0, -9, -11])
  assert_eq(decode_vlq_segment("gB"), [16])
  let mut bad_vlq = false
  try {
    ignore(decode_vlq_segment("A!"))
  } catch {
    InvalidArgument(_) => bad_vlq = true
    _ => ()
  }
  assert_true(bad_vlq)

  // 2. Standard SourceMap v3 (`sourceRoot`, `sourcesContent`, 5-field names, 1-field unmapped gap, JS stack styles)
  let v3_json =
    #|{
    #|  "version": 3,
    #|  "file": "dist/bundle.min.js",
    #|  "sourceRoot": "src/ui",
    #|  "sources": ["Button.tsx", "file:///abs/App.tsx"],
    #|  "sourcesContent": ["export const onTap = () => { throw new Error('tap'); };\n", null],
    #|  "names": ["onTap", "renderApp"],
    #|  "mappings": "AAAA,IAAIA,MAAM;ACCV,QAAQC"
    #|}
  let v3 = SourceMap::parse(v3_json, include_sources_content=true)
  assert_eq(v3.file(), "dist/bundle.min.js")
  assert_eq(v3.source_root(), "src/ui")
  assert_eq(v3.sources(), ["src/ui/Button.tsx", "file:///abs/App.tsx"])
  assert_eq(v3.raw_sources(), ["Button.tsx", "file:///abs/App.tsx"])
  assert_eq(v3.names(), ["onTap", "renderApp"])
  assert_true(v3.source_content(0) is Some(_))
  assert_eq(v3.source_content(1), None)

  // Line 1, col 5 (0-based col 4 -> `IAAIA` => gen_col=4, src=0, line=0, col=4, name="onTap")
  assert_eq(
    v3.lookup(1, 5),
    Some({
      source: "src/ui/Button.tsx",
      source_index: 0,
      line: 1,
      column: 5,
      name: Some("onTap"),
    }),
  )
  // Line 1, col 11 (0-based col 10 -> hits 1-field unmapped segment `MAAM`? Wait: `MAAM` is 4-field! Let's check line 2!)
  // Line 2 (`;ACCV,QAAQC`): `ACCV` -> gen_col=0, src=1, line=1, col=-6+10=4? Let's verify exact coordinates:
  // Seg 0 (`AAAA`): gen=0, src=0, line=0, col=0
  // Seg 1 (`IAAIA`): gen=4, src=0, line=0, col=4, name=0 ("onTap")
  // Seg 2 (`MAAM`): gen=10, src=0, line=0, col=10, name=None
  // Line 2 Seg 0 (`ACCV`): gen=0, src=1, line=1, col=10+(-10)=0? `V` = 21 => neg(10) = -10 => col=0!
  // Line 2 Seg 1 (`QAAQC`): gen=8, src=1, line=1, col=8, name=1 ("renderApp")
  assert_eq(
    v3.lookup(2, 9),
    Some({
      source: "file:///abs/App.tsx",
      source_index: 1,
      line: 2,
      column: 9,
      name: Some("renderApp"),
    }),
  )

  // Multi-format JS stack symbolication (`prefer_map_names=true` restores minified `a`/`b`, preserves `[native code]`)
  let minified_stack =
    #|Error: tap failed
    #|    at a (file:///dist/bundle.min.js:1:6)
    #|    at b (C:\app\dist\bundle.min.js:2:10)
    #|    at Array.forEach (native)
    #|    at dist/bundle.min.js:1:11
    #|b@http://localhost:8081/bundle.min.js:2:9
  let sym_js = v3.symbolicate_stack(minified_stack, prefer_map_names=true)
  assert_true(sym_js.contains("at onTap (src/ui/Button.tsx:1:5)"))
  assert_true(sym_js.contains("at renderApp (file:///abs/App.tsx:2:9)"))
  assert_true(sym_js.contains("at Array.forEach (native)"))
  assert_true(sym_js.contains("at src/ui/Button.tsx:1:11"))
  assert_true(sym_js.contains("renderApp@file:///abs/App.tsx:2:9"))

  // 3. Metro / Hermes `x_facebook_sources` + 1-field unmapped segment + Indexed SourceMap (`sections`)
  let fb_sec_json =
    #|{
    #|  "version": 3,
    #|  "sections": [
    #|    {
    #|      "offset": { "line": 0, "column": 100 },
    #|      "map": {
    #|        "version": 3,
    #|        "sources": ["Screen.tsx"],
    #|        "mappings": "AAAA,KAII,Q",
    #|        "x_facebook_sources": [
    #|          [{"names": ["<global>", "handleSubmit"], "mappings": "AAC;ECG"}]
    #|        ]
    #|      }
    #|    }
    #|  ]
    #|}
  let fb_sm = SourceMap::parse(fb_sec_json)
  // Virtual offset 105 -> mapped to Screen.tsx line 5 col 5 inside `handleSubmit`!
  let fb_loc = fb_sm.lookup_hbc_offset(105)
  assert_eq(
    fb_loc,
    Some({
      source: "Screen.tsx",
      source_index: 0,
      line: 5,
      column: 5,
      name: Some("handleSubmit"),
    }),
  )
  // Virtual offset 120 -> hits 1-field unmapped segment `Q` (+8 => 113), so returns `None`!
  assert_eq(fb_sm.lookup_hbc_offset(120), None)
  // Anonymous HBC frame resolves enclosing function name `handleSubmit` via `x_facebook_sources`!
  let anon_hbc = "TypeError: oops\n    at anonymous (address at app.hbc:1:105)"
  assert_eq(
    fb_sm.symbolicate_stack(anon_hbc),
    "TypeError: oops\n    at handleSubmit (Screen.tsx:5:5)",
  )

  // 4. Live end-to-end execution of REAL `hermesc -O0 -parse-ts -transform-ts -output-source-map` `.hbc` + `.hbc.map`!
  // Source `demo.ts`:
  //   1: function innerCrash(x: number): number {
  //   2:   if (x > 0) {
  //   3:     throw new Error("boom:" + x);
  //   4:   }
  //   5:   return x;
  //   6: }
  //   7: function outerCall(): number {
  //   8:   return innerCrash(42);
  //   9: }
  //  10: outerCall();
  let real_hbc : Bytes = b"\xc6\x1f\xbc\x03\xc1\x03\x19\x1f\x64\x00\x00\x00\xa1\xc7\x54\x36\x27\xc1\xfe\x4c\x45\x46\x82\xec\x50\x95\xf9\xb2\xca\x8b\xd5\xd4\xc0\x01\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x02\x00\x00\x00\x03\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x23\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x9c\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xf0\x00\x00\x02\x41\x40\x00\x00\x0c\x01\x02\x02\x31\x01\x00\x04\x4c\xc0\x00\x00\x0e\x02\x00\x02\x7d\x01\x00\x02\x1d\x00\x01\x00\x0d\x01\x00\x02\x02\x00\x00\x00\x03\x00\x00\x80\xd0\xa3\x02\x91\x3f\x67\x2f\xfb\x91\x95\xac\xba\x00\x00\x00\x05\x0a\x00\x00\x06\x16\x00\x00\x05\x20\x00\x00\x0a\x34\x00\x00\x09\x62\x6f\x6f\x6d\x3a\x67\x6c\x6f\x62\x61\x6c\x45\x72\x72\x6f\x72\x69\x6e\x6e\x65\x72\x43\x72\x61\x73\x68\x6f\x75\x74\x65\x72\x43\x61\x6c\x6c\x00\x42\x01\x00\x00\x00\x00\x44\x03\x00\x00\x00\x44\x04\x00\x00\x00\x85\x02\x01\x01\x00\x3e\x03\x4b\x03\x02\x00\x03\x00\x85\x01\x01\x02\x00\x3e\x02\x4b\x02\x01\x01\x04\x00\x94\x02\x10\x01\x02\x3e\x02\x45\x02\x02\x00\x04\x94\x03\x6d\x02\x02\x03\x10\x01\x02\x77\x01\x35\x02\x00\x43\x04\x02\x01\x00\x00\x00\x8a\x02\x01\x38\x04\x00\x02\x3c\x02\x04\x00\x98\x01\x1c\x02\x02\x01\xb2\x09\x02\x3c\x02\x04\x00\x77\x02\x3e\x02\x49\x02\x02\x00\x02\x00\x3c\x01\x04\x00\x91\x03\x00\x00\x1e\x03\x03\x01\x87\x01\x02\x01\x10\x06\x01\x10\x05\x03\x6c\x02\x02\x02\x89\x01\x01\x02\x7a\x01\x35\x01\x00\x43\x00\x01\x00\x00\x00\x00\x3e\x01\x45\x01\x01\x00\x03\x94\x02\x8c\x03\x2a\x6f\x01\x01\x02\x03\x77\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x3d\x43\x0f\x65\xf7\xb4\x96\x63\x92\xce\xd6\x16\xc5\xd1\xc9\x69\x65\xab\xcf\xba"
  let real_hbc_map =
    #|{"version":3,"sources":["demo.ts"],"mappings":"AAAA,AAAA,MAAA,KAAA,KAAA,OAAA,MAAA,OAAA,MAAA,OASA,OAAS,OAAE,EATX,AAAA,GAAA,OAAA,GAAA,IACM,MAAA,IAAJ,GAGO,IAAP,IAFY,MAAgB,QAAV,IAAD,UAAA,IAAA,IAAf,EAIJ,AAAA,GAAA,SACS,UAAU,KAAjB;","x_hermes_function_offsets":{"0":[0,65,141]}}

  let hbc_sm = SourceMap::parse(real_hbc_map)
  assert_true(hbc_sm.mapping_count() > 20)

  let rt = Runtime::new(config=Config::watchos())
  let raw_err : HermesError = try {
    ignore(rt.eval_bytecode_view(real_hbc[:], source_url="demo.hbc"))
    abort("expected demo.hbc to throw JsException")
  } catch {
    e => e
  }
  rt.close()

  assert_true(raw_err.message().contains("address at demo.hbc:1:"))
  let sym_err = hbc_sm.symbolicate_error(raw_err)
  let sym_msg = sym_err.message()
  assert_true(sym_msg.contains("boom:42"))
  assert_true(!sym_msg.contains("address at demo.hbc"))
  assert_true(sym_msg.contains("at innerCrash (demo.ts:3:"))
  assert_true(sym_msg.contains("at outerCall (demo.ts:8:"))
  assert_true(sym_msg.contains("at global (demo.ts:10:"))
}
