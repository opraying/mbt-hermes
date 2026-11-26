// Pure-MoonBit SourceMap v3 (RFC-8259 + Base64-VLQ), Indexed SourceMap (`sections`),
// and Hermes `.hbc.map` (`x_hermes_function_offsets` + `x_facebook_sources`) parser
// and stack-trace symbolicator. Zero C++ static kit dependencies.

///|
/// Resolved original source position produced by `SourceMap::lookup` / `lookup_hbc_offset`.
#derive(Eq, Debug)
pub(all) struct SourceLocation {
  /// Original source path (`sourceRoot` applied when non-empty).
  source : String
  /// 0-based index into `SourceMap::sources()`.
  source_index : Int32
  /// 1-based original line number (`>= 1`).
  line : Int32
  /// 1-based original column number (`>= 1`).
  column : Int32
  /// Optional symbol/function name from VLQ `names` or Hermes `x_facebook_sources`.
  name : String?
}

///|
pub extend SourceLocation with Eq::{equal, not_equal}

///|
pub extend SourceLocation with @debug.Debug::{to_repr}

///|
pub impl Show for SourceLocation with fn output(self, logger) {
  logger.write_string("\{self.source}:\{self.line}:\{self.column}")
}

///|
pub extend SourceLocation with Show::{output, to_string}

///|
priv struct MapSegment {
  gen_col : Int32
  src_idx : Int32
  src_line : Int32
  src_col : Int32
  name_idx : Int32
  seq : Int32
}

///|
priv struct FbFuncEntry {
  line : Int32
  col : Int32
  name : String
}

///|
/// Parsed SourceMap v3 / Indexed SourceMap (`sections`) / Hermes `.hbc.map` table
/// supporting `O(log N)` coordinate lookup and Hermes stack-trace symbolication.
pub struct SourceMap {
  priv file_name : String
  priv source_root_prefix : String
  priv sources_raw : Array[String]
  priv sources_resolved : Array[String]
  priv sources_content : Array[String?]
  priv names_list : Array[String]
  priv lines : Array[Array[MapSegment]]
  priv func_offsets : Map[Int32, Array[Int32]]
  priv fb_func_maps : Array[Array[FbFuncEntry]?]
  priv total_mappings : Int32
}

///|
fn b64_digit(byte_val : Int32) -> Int32 {
  if byte_val >= 0x41 && byte_val <= 0x5A {
    byte_val - 0x41
  } else if byte_val >= 0x61 && byte_val <= 0x7A {
    byte_val - 0x61 + 26
  } else if byte_val >= 0x30 && byte_val <= 0x39 {
    byte_val - 0x30 + 52
  } else if byte_val == 0x2B {
    62
  } else if byte_val == 0x2F {
    63
  } else {
    -1
  }
}

///|
fn decode_one_vlq(
  buf : BytesView,
  pos : Int32,
  end : Int32,
) -> (Int32, Int32) raise HermesError {
  let mut idx = pos
  let mut shift = 0
  let mut vlq = 0
  while idx < end {
    let digit = b64_digit(buf[idx].to_int())
    if digit < 0 {
      raise InvalidArgument(
        message="invalid Base64-VLQ character at byte offset \{idx}",
      )
    }
    idx += 1
    if shift > 30 {
      raise InvalidArgument(
        message="Base64-VLQ integer overflow at byte offset \{idx}",
      )
    }
    vlq = vlq | ((digit & 31) << shift)
    shift += 5
    if (digit & 32) == 0 {
      let is_neg = (vlq & 1) != 0
      let mag = (vlq.reinterpret_as_uint() >> 1).reinterpret_as_int()
      let signed_val = if is_neg { -mag } else { mag }
      return (signed_val, idx)
    }
  }
  raise InvalidArgument(message="truncated Base64-VLQ continuation sequence")
}

///|
/// Decode a single comma-free Base64-VLQ segment (e.g. `"AAAA"`, `"IAFY"`) into signed integers.
pub fn decode_vlq_segment(segment : String) -> Array[Int32] raise HermesError {
  let bytes = @utf8.encode(segment)
  let view = bytes[:]
  let out : Array[Int32] = []
  let mut pos = 0
  let len = view.length()
  while pos < len {
    let (v, next_pos) = decode_one_vlq(view, pos, len)
    out.push(v)
    pos = next_pos
  }
  out
}

///|
fn apply_source_root(source_root : String, src : String) -> String {
  if source_root == "" || src == "" {
    return src
  }
  if src.contains("://") {
    return src
  }
  if src.has_prefix("/") && !source_root.contains("://") {
    return src
  }
  if source_root.has_suffix("/") {
    "\{source_root}\{src}"
  } else if src.has_prefix("/") {
    "\{source_root}\{src}"
  } else {
    "\{source_root}/\{src}"
  }
}

///|
fn is_json_ws(b : Int32) -> Bool {
  // Integer compares: this runs once per source-map byte. VT/FF stay excluded.
  b == 0x20 || b == 0x09 || b == 0x0A || b == 0x0D
}

///|
fn skip_ws(buf : BytesView, pos : Int32) -> Int32 {
  let mut i = pos
  let n = buf.length()
  while i < n && is_json_ws(buf[i].to_int()) {
    i += 1
  }
  i
}

///|
fn hex_nibble(b : Int32) -> Int32 {
  if b >= 0x30 && b <= 0x39 {
    b - 0x30
  } else if b >= 0x41 && b <= 0x46 {
    b - 0x41 + 10
  } else if b >= 0x61 && b <= 0x66 {
    b - 0x61 + 10
  } else {
    -1
  }
}

///|
fn is_ascii_digit_byte(b : Int32) -> Bool {
  b >= 0x30 && b <= 0x39
}

///|
fn parse_hex4(buf : BytesView, pos : Int32) -> Int32 raise HermesError {
  if pos + 4 > buf.length() {
    raise InvalidArgument(message="truncated \\uXXXX escape in SourceMap JSON")
  }
  let mut acc = 0
  for k in 0..<4 {
    let nib = hex_nibble(buf[pos + k].to_int())
    if nib < 0 {
      raise InvalidArgument(
        message="invalid hex digit in \\uXXXX escape in SourceMap JSON",
      )
    }
    acc = (acc << 4) | nib
  }
  acc
}

///|
fn parse_json_string(
  buf : BytesView,
  start : Int32,
) -> (String, Int32) raise HermesError {
  let n = buf.length()
  if start >= n || buf[start].to_int() != 0x22 {
    raise InvalidArgument(
      message="expected '\"' in SourceMap JSON at offset \{start}",
    )
  }
  let mut i = start + 1
  let mut has_escape = false
  while i < n {
    let b = buf[i].to_int()
    if b == 0x22 {
      if !has_escape {
        return (@utf8.decode_lossy(buf[start + 1:i]), i + 1)
      }
      break
    }
    if b == 0x5C {
      has_escape = true
      i += 2
      continue
    }
    if b < 0x20 {
      raise InvalidArgument(
        message="unescaped control character in SourceMap JSON string",
      )
    }
    i += 1
  }
  if i >= n {
    raise InvalidArgument(message="unterminated string in SourceMap JSON")
  }
  let sb = StringBuilder()
  let mut p = start + 1
  let mut run_start = p
  while p < n {
    let b = buf[p].to_int()
    if b == 0x22 {
      if p > run_start {
        sb.write_string(@utf8.decode_lossy(buf[run_start:p]))
      }
      return (sb.to_string(), p + 1)
    }
    if b == 0x5C {
      if p > run_start {
        sb.write_string(@utf8.decode_lossy(buf[run_start:p]))
      }
      p += 1
      if p >= n {
        raise InvalidArgument(message="unterminated escape in SourceMap JSON")
      }
      let esc = buf[p].to_int()
      p += 1
      match esc {
        0x22 => sb.write_char('"')
        0x5C => sb.write_char('\\')
        0x2F => sb.write_char('/')
        0x62 => sb.write_char('\u0008')
        0x66 => sb.write_char('\u000C')
        0x6E => sb.write_char('\n')
        0x72 => sb.write_char('\r')
        0x74 => sb.write_char('\t')
        0x75 => {
          let hi = parse_hex4(buf, p)
          p += 4
          if hi >= 0xD800 && hi <= 0xDBFF {
            if p + 6 <= n &&
              buf[p].to_int() == 0x5C &&
              buf[p + 1].to_int() == 0x75 {
              let lo = parse_hex4(buf, p + 2)
              if lo >= 0xDC00 && lo <= 0xDFFF {
                p += 6
                let cp = 0x10000 + ((hi - 0xD800) << 10) + (lo - 0xDC00)
                sb.write_char(cp.unsafe_to_char())
              } else {
                sb.write_char('\uFFFD')
              }
            } else {
              sb.write_char('\uFFFD')
            }
          } else if hi >= 0xDC00 && hi <= 0xDFFF {
            sb.write_char('\uFFFD')
          } else {
            sb.write_char(hi.unsafe_to_char())
          }
        }
        _ =>
          raise InvalidArgument(
            message="invalid JSON escape sequence in SourceMap",
          )
      }
      run_start = p
      continue
    }
    p += 1
  }
  raise InvalidArgument(message="unterminated string in SourceMap JSON")
}

///|
fn parse_json_raw_string_slice(
  buf : BytesView,
  start : Int32,
) -> (BytesView, Bool, Int32) raise HermesError {
  let n = buf.length()
  if start >= n || buf[start].to_int() != 0x22 {
    raise InvalidArgument(
      message="expected string in SourceMap JSON at offset \{start}",
    )
  }
  let mut i = start + 1
  let mut has_escape = false
  while i < n {
    let b = buf[i].to_int()
    if b == 0x22 {
      return (buf[start + 1:i], has_escape, i + 1)
    }
    if b == 0x5C {
      has_escape = true
      i += 2
      continue
    }
    if b < 0x20 {
      raise InvalidArgument(
        message="unescaped control character in SourceMap JSON",
      )
    }
    i += 1
  }
  raise InvalidArgument(message="unterminated string in SourceMap JSON")
}

///|
fn parse_json_int(
  buf : BytesView,
  start : Int32,
) -> (Int32, Int32) raise HermesError {
  let n = buf.length()
  let mut i = start
  let mut neg = false
  if i < n && buf[i].to_int() == 0x2D {
    neg = true
    i += 1
  }
  if i >= n || buf[i].to_int() < 0x30 || buf[i].to_int() > 0x39 {
    raise InvalidArgument(
      message="expected integer in SourceMap JSON at offset \{start}",
    )
  }
  let mut acc = 0
  while i < n {
    let b = buf[i].to_int()
    if b < 0x30 || b > 0x39 {
      break
    }
    acc = acc * 10 + (b - 0x30)
    i += 1
  }
  if i < n &&
    (
      buf[i].to_int() == 0x2E ||
      buf[i].to_int() == 0x65 ||
      buf[i].to_int() == 0x45
    ) {
    raise InvalidArgument(
      message="expected integer, got float in SourceMap JSON",
    )
  }
  (if neg { -acc } else { acc }, i)
}

///|
fn match_literal(
  buf : BytesView,
  pos : Int32,
  lit : Bytes,
) -> Int32 raise HermesError {
  if pos > buf.length() || !buf[pos:].has_prefix(lit) {
    raise InvalidArgument(
      message="invalid literal in SourceMap JSON at offset \{pos}",
    )
  }
  pos + lit.length()
}

///|
fn skip_json_value(buf : BytesView, start : Int32) -> Int32 raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p >= n {
    raise InvalidArgument(message="unexpected EOF in SourceMap JSON")
  }
  let c = buf[p].to_int()
  if c == 0x22 {
    let (_, _, next_p) = parse_json_raw_string_slice(buf, p)
    return next_p
  }
  if c == 0x7B {
    let mut i = skip_ws(buf, p + 1)
    if i < n && buf[i].to_int() == 0x7D {
      return i + 1
    }
    while i < n {
      let (_, _, after_key) = parse_json_raw_string_slice(buf, i)
      i = skip_ws(buf, after_key)
      if i >= n || buf[i].to_int() != 0x3A {
        raise InvalidArgument(message="expected ':' in SourceMap JSON object")
      }
      i = skip_json_value(buf, i + 1)
      i = skip_ws(buf, i)
      if i < n && buf[i].to_int() == 0x2C {
        i = skip_ws(buf, i + 1)
        continue
      }
      if i < n && buf[i].to_int() == 0x7D {
        return i + 1
      }
      raise InvalidArgument(
        message="expected ',' or '}' in SourceMap JSON object",
      )
    }
    raise InvalidArgument(message="unterminated object in SourceMap JSON")
  }
  if c == 0x5B {
    let mut i = skip_ws(buf, p + 1)
    if i < n && buf[i].to_int() == 0x5D {
      return i + 1
    }
    while i < n {
      i = skip_json_value(buf, i)
      i = skip_ws(buf, i)
      if i < n && buf[i].to_int() == 0x2C {
        i = skip_ws(buf, i + 1)
        continue
      }
      if i < n && buf[i].to_int() == 0x5D {
        return i + 1
      }
      raise InvalidArgument(
        message="expected ',' or ']' in SourceMap JSON array",
      )
    }
    raise InvalidArgument(message="unterminated array in SourceMap JSON")
  }
  if c == 0x74 {
    return match_literal(buf, p, b"true")
  }
  if c == 0x66 {
    return match_literal(buf, p, b"false")
  }
  if c == 0x6E {
    return match_literal(buf, p, b"null")
  }
  if c == 0x2D || is_ascii_digit_byte(c) {
    let mut i = p
    if buf[i].to_int() == 0x2D {
      i += 1
    }
    if i >= n || !is_ascii_digit_byte(buf[i].to_int()) {
      raise InvalidArgument(message="invalid number in SourceMap JSON")
    }
    while i < n && is_ascii_digit_byte(buf[i].to_int()) {
      i += 1
    }
    if i < n && buf[i].to_int() == 0x2E {
      i += 1
      if i >= n || !is_ascii_digit_byte(buf[i].to_int()) {
        raise InvalidArgument(message="invalid decimal in SourceMap JSON")
      }
      while i < n && is_ascii_digit_byte(buf[i].to_int()) {
        i += 1
      }
    }
    if i < n && (buf[i].to_int() == 0x65 || buf[i].to_int() == 0x45) {
      i += 1
      if i < n && (buf[i].to_int() == 0x2B || buf[i].to_int() == 0x2D) {
        i += 1
      }
      if i >= n || !is_ascii_digit_byte(buf[i].to_int()) {
        raise InvalidArgument(message="invalid exponent in SourceMap JSON")
      }
      while i < n && is_ascii_digit_byte(buf[i].to_int()) {
        i += 1
      }
    }
    return i
  }
  raise InvalidArgument(
    message="unexpected token in SourceMap JSON at offset \{p}",
  )
}

///|
fn parse_string_array(
  buf : BytesView,
  start : Int32,
) -> (Array[String], Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p >= n || buf[p].to_int() != 0x5B {
    raise InvalidArgument(
      message="expected '[' for string array in SourceMap JSON",
    )
  }
  let out : Array[String] = []
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x5D {
    return (out, i + 1)
  }
  while i < n {
    if buf[i].to_int() == 0x6E {
      i = match_literal(buf, i, b"null")
      out.push("")
    } else {
      let (s, next_i) = parse_json_string(buf, i)
      out.push(s)
      i = next_i
    }
    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x5D {
      return (out, i + 1)
    }
    raise InvalidArgument(
      message="expected ',' or ']' in SourceMap string array",
    )
  }
  raise InvalidArgument(message="unterminated string array in SourceMap JSON")
}

///|
fn parse_nullable_string_array(
  buf : BytesView,
  start : Int32,
) -> (Array[String?], Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p < n && buf[p].to_int() == 0x6E {
    return ([], match_literal(buf, p, b"null"))
  }
  if p >= n || buf[p].to_int() != 0x5B {
    raise InvalidArgument(
      message="expected '[' for sourcesContent in SourceMap JSON",
    )
  }
  let out : Array[String?] = []
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x5D {
    return (out, i + 1)
  }
  while i < n {
    if buf[i].to_int() == 0x6E {
      i = match_literal(buf, i, b"null")
      out.push(None)
    } else {
      let (s, next_i) = parse_json_string(buf, i)
      out.push(Some(s))
      i = next_i
    }
    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x5D {
      return (out, i + 1)
    }
    raise InvalidArgument(
      message="expected ',' or ']' in SourceMap sourcesContent",
    )
  }
  raise InvalidArgument(message="unterminated sourcesContent in SourceMap JSON")
}

///|
fn parse_int_array(
  buf : BytesView,
  start : Int32,
) -> (Array[Int32], Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p >= n || buf[p].to_int() != 0x5B {
    raise InvalidArgument(
      message="expected '[' for integer array in SourceMap JSON",
    )
  }
  let out : Array[Int32] = []
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x5D {
    return (out, i + 1)
  }
  while i < n {
    let (v, next_i) = parse_json_int(buf, i)
    out.push(v)
    i = skip_ws(buf, next_i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x5D {
      return (out, i + 1)
    }
    raise InvalidArgument(
      message="expected ',' or ']' in SourceMap integer array",
    )
  }
  raise InvalidArgument(message="unterminated integer array in SourceMap JSON")
}

///|
fn parse_hermes_func_offsets(
  buf : BytesView,
  start : Int32,
) -> (Map[Int32, Array[Int32]], Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  let out : Map[Int32, Array[Int32]] = Map([])
  if p < n && buf[p].to_int() == 0x6E {
    return (out, match_literal(buf, p, b"null"))
  }
  if p >= n || buf[p].to_int() != 0x7B {
    return (out, skip_json_value(buf, p))
  }
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x7D {
    return (out, i + 1)
  }
  while i < n {
    let (key_str, after_key) = parse_json_string(buf, i)
    i = skip_ws(buf, after_key)
    if i >= n || buf[i].to_int() != 0x3A {
      raise InvalidArgument(message="expected ':' in x_hermes_function_offsets")
    }
    i = skip_ws(buf, i + 1)
    if i < n && buf[i].to_int() == 0x5B {
      let (arr, next_i) = parse_int_array(buf, i)
      let key_bytes = @utf8.encode(key_str)
      let seg_idx = try {
        let (k, end_k) = parse_json_int(key_bytes[:], 0)
        if end_k == key_bytes.length() && k >= 0 {
          k
        } else {
          -1
        }
      } catch {
        _ => -1
      }
      if seg_idx >= 0 {
        arr.sort()
        out.set(seg_idx, arr)
      }
      i = next_i
    } else {
      i = skip_json_value(buf, i)
    }
    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x7D {
      return (out, i + 1)
    }
    raise InvalidArgument(
      message="expected ',' or '}' in x_hermes_function_offsets",
    )
  }
  raise InvalidArgument(message="unterminated x_hermes_function_offsets")
}

///|
fn decode_fb_function_map(
  names : Array[String],
  mappings_view : BytesView,
) -> Array[FbFuncEntry] raise HermesError {
  let entries : Array[FbFuncEntry] = []
  let len = mappings_view.length()
  let mut pos = 0
  let mut line = 1
  let mut col = 0
  let mut name_idx = 0
  let mut first_in_group = true
  while pos < len {
    let b = mappings_view[pos].to_int()
    if b == 0x3B {
      first_in_group = true
      col = 0
      pos += 1
      continue
    }
    if b == 0x2C {
      first_in_group = false
      pos += 1
      continue
    }
    let (col_delta, p1) = decode_one_vlq(mappings_view, pos, len)
    let (name_delta, p2) = decode_one_vlq(mappings_view, p1, len)
    col += col_delta
    name_idx += name_delta
    if first_in_group {
      let (line_delta, p3) = decode_one_vlq(mappings_view, p2, len)
      // Metro's initial `line` accumulator starts at 0 before the first `line_delta` (>= 1)
      if entries.length() == 0 {
        line = line_delta
      } else {
        line += line_delta
      }
      pos = p3
      first_in_group = false
    } else {
      pos = p2
    }
    if name_idx >= 0 && name_idx < names.length() {
      let line_0 = if line > 0 { line - 1 } else { 0 }
      entries.push({ line: line_0, col, name: names[name_idx], })
    }
  }
  entries
}

///|
fn parse_fb_sources(
  buf : BytesView,
  start : Int32,
) -> (Array[Array[FbFuncEntry]?], Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  let out : Array[Array[FbFuncEntry]?] = []
  if p < n && buf[p].to_int() == 0x6E {
    return (out, match_literal(buf, p, b"null"))
  }
  if p >= n || buf[p].to_int() != 0x5B {
    return (out, skip_json_value(buf, p))
  }
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x5D {
    return (out, i + 1)
  }
  while i < n {
    if buf[i].to_int() == 0x6E {
      i = match_literal(buf, i, b"null")
      out.push(None)
    } else if buf[i].to_int() == 0x5B {
      // Each non-null source entry is `[ [ "<global>", "fnA", ... ], "VLQ..." ]` (or `[ null ]`)
      let mut j = skip_ws(buf, i + 1)
      if j < n && buf[j].to_int() == 0x5D {
        out.push(None)
        i = j + 1
      } else if j < n && buf[j].to_int() == 0x5B {
        // Could be Metro `[ { names, mappings } ]` or `[ ["names"...], "mappings" ]`
        let inner_peek = skip_ws(buf, j + 1)
        if inner_peek < n &&
          (buf[inner_peek].to_int() == 0x22 || buf[inner_peek].to_int() == 0x5D) {
          let (fn_names, after_names) = parse_string_array(buf, j)
          j = skip_ws(buf, after_names)
          if j < n && buf[j].to_int() == 0x2C {
            j = skip_ws(buf, j + 1)
            let (map_str, after_map) = parse_json_string(buf, j)
            let map_bytes = @utf8.encode(map_str)
            let parsed_entries = decode_fb_function_map(fn_names, map_bytes[:]) catch {
              _ => []
            }
            out.push(
              if parsed_entries.length() > 0 {
                Some(parsed_entries)
              } else {
                None
              },
            )
            j = skip_ws(buf, after_map)
            while j < n && buf[j].to_int() == 0x2C {
              j = skip_json_value(buf, j + 1)
              j = skip_ws(buf, j)
            }
            if j >= n || buf[j].to_int() != 0x5D {
              raise InvalidArgument(
                message="unterminated entry in x_facebook_sources",
              )
            }
            i = j + 1
          } else {
            out.push(None)
            i = skip_json_value(buf, i)
          }
        } else {
          out.push(None)
          i = skip_json_value(buf, i)
        }
      } else if j < n && buf[j].to_int() == 0x7B {
        // Metro object form `[{ "names": [...], "mappings": "..." }]`
        let mut fn_names : Array[String] = []
        let mut fn_mappings = ""
        let mut k = skip_ws(buf, j + 1)
        if k < n && buf[k].to_int() == 0x7D {
          k += 1
        } else {
          while k < n {
            let (fk, after_fk) = parse_json_string(buf, k)
            k = skip_ws(buf, after_fk)
            if k >= n || buf[k].to_int() != 0x3A {
              raise InvalidArgument(
                message="expected ':' in x_facebook_sources metadata",
              )
            }
            k = skip_ws(buf, k + 1)
            if fk == "names" {
              let (ns, nk) = parse_string_array(buf, k)
              fn_names = ns
              k = nk
            } else if fk == "mappings" {
              let (ms, nk) = parse_json_string(buf, k)
              fn_mappings = ms
              k = nk
            } else {
              k = skip_json_value(buf, k)
            }
            k = skip_ws(buf, k)
            if k < n && buf[k].to_int() == 0x2C {
              k = skip_ws(buf, k + 1)
              continue
            }
            if k < n && buf[k].to_int() == 0x7D {
              k += 1
              break
            }
            raise InvalidArgument(
              message="invalid object in x_facebook_sources",
            )
          }
        }
        let map_bytes = @utf8.encode(fn_mappings)
        let parsed_entries = if fn_mappings != "" {
          decode_fb_function_map(fn_names, map_bytes[:]) catch {
            _ => []
          }
        } else {
          []
        }
        out.push(
          if parsed_entries.length() > 0 {
            Some(parsed_entries)
          } else {
            None
          },
        )
        k = skip_ws(buf, k)
        while k < n && buf[k].to_int() == 0x2C {
          k = skip_json_value(buf, k + 1)
          k = skip_ws(buf, k)
        }
        if k >= n || buf[k].to_int() != 0x5D {
          raise InvalidArgument(
            message="unterminated array in x_facebook_sources",
          )
        }
        i = k + 1
      } else {
        out.push(None)
        i = skip_json_value(buf, i)
      }
    } else {
      out.push(None)
      i = skip_json_value(buf, i)
    }
    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x5D {
      return (out, i + 1)
    }
    raise InvalidArgument(message="expected ',' or ']' in x_facebook_sources")
  }
  raise InvalidArgument(message="unterminated x_facebook_sources")
}

///|
fn decode_mappings_bytes(
  view : BytesView,
) -> (Array[Array[MapSegment]], Int32) raise HermesError {
  let lines : Array[Array[MapSegment]] = []
  let mut cur_line : Array[MapSegment] = []
  let mut cur_sorted = true
  let mut prev_gen_col = -1
  let mut seq = 0
  let mut total = 0

  let mut gen_col = 0
  let mut src_idx = 0
  let mut src_line = 0
  let mut src_col = 0
  let mut name_idx = 0

  let len = view.length()
  let mut pos = 0
  while pos < len {
    let b = view[pos].to_int()
    if b == 0x3B {
      if !cur_sorted {
        cur_line.sort_by(fn(a, c) {
          let cmp = a.gen_col.compare(c.gen_col)
          if cmp != 0 {
            cmp
          } else {
            a.seq.compare(c.seq)
          }
        })
      }
      lines.push(cur_line)
      cur_line = []
      cur_sorted = true
      prev_gen_col = -1
      gen_col = 0
      pos += 1
      continue
    }
    if b == 0x2C {
      pos += 1
      continue
    }

    let (f0, p1) = decode_one_vlq(view, pos, len)
    gen_col += f0
    if gen_col < 0 {
      raise InvalidArgument(
        message="negative generated column in SourceMap mappings",
      )
    }
    pos = p1

    let at_seg_end = pos >= len ||
      view[pos].to_int() == 0x2C ||
      view[pos].to_int() == 0x3B
    if at_seg_end {
      if gen_col < prev_gen_col {
        cur_sorted = false
      }
      prev_gen_col = gen_col
      cur_line.push({
        gen_col,
        src_idx: -1,
        src_line: -1,
        src_col: -1,
        name_idx: -1,
        seq,
      })
      seq += 1
      total += 1
      continue
    }

    let (f1, p2) = decode_one_vlq(view, pos, len)
    if p2 >= len || view[p2].to_int() == 0x2C || view[p2].to_int() == 0x3B {
      raise InvalidArgument(
        message="invalid 2-field VLQ segment in SourceMap mappings",
      )
    }
    let (f2, p3) = decode_one_vlq(view, p2, len)
    if p3 >= len || view[p3].to_int() == 0x2C || view[p3].to_int() == 0x3B {
      raise InvalidArgument(
        message="invalid 3-field VLQ segment in SourceMap mappings",
      )
    }
    let (f3, p4) = decode_one_vlq(view, p3, len)
    src_idx += f1
    src_line += f2
    src_col += f3
    pos = p4

    let mut seg_name = -1
    if pos < len && view[pos].to_int() != 0x2C && view[pos].to_int() != 0x3B {
      let (f4, p5) = decode_one_vlq(view, pos, len)
      name_idx += f4
      seg_name = name_idx
      pos = p5
      while pos < len &&
            view[pos].to_int() != 0x2C &&
            view[pos].to_int() != 0x3B {
        let (_, p_extra) = decode_one_vlq(view, pos, len)
        pos = p_extra
      }
    }

    if gen_col < prev_gen_col {
      cur_sorted = false
    }
    prev_gen_col = gen_col
    cur_line.push({
      gen_col,
      src_idx,
      src_line,
      src_col,
      name_idx: seg_name,
      seq,
    })
    seq += 1
    total += 1
  }

  if cur_line.length() > 0 || lines.length() > 0 {
    if !cur_sorted {
      cur_line.sort_by(fn(a, c) {
        let cmp = a.gen_col.compare(c.gen_col)
        if cmp != 0 {
          cmp
        } else {
          a.seq.compare(c.seq)
        }
      })
    }
    lines.push(cur_line)
  }

  (lines, total)
}

///|
fn parse_section_offset(
  buf : BytesView,
  start : Int32,
) -> (Int32, Int32, Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p >= n || buf[p].to_int() != 0x7B {
    raise InvalidArgument(
      message="expected '{' for section offset in Indexed SourceMap",
    )
  }
  let mut line = -1
  let mut col = -1
  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x7D {
    raise InvalidArgument(message="empty section offset in Indexed SourceMap")
  }
  while i < n {
    let (k, after_k) = parse_json_string(buf, i)
    i = skip_ws(buf, after_k)
    if i >= n || buf[i].to_int() != 0x3A {
      raise InvalidArgument(message="expected ':' in section offset")
    }
    i = skip_ws(buf, i + 1)
    if k == "line" {
      let (v, ni) = parse_json_int(buf, i)
      line = v
      i = ni
    } else if k == "column" {
      let (v, ni) = parse_json_int(buf, i)
      col = v
      i = ni
    } else {
      i = skip_json_value(buf, i)
    }
    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x7D {
      if line < 0 || col < 0 {
        raise InvalidArgument(
          message="section offset requires non-negative line and column",
        )
      }
      return (line, col, i + 1)
    }
    raise InvalidArgument(message="expected ',' or '}' in section offset")
  }
  raise InvalidArgument(
    message="unterminated section offset in Indexed SourceMap",
  )
}

///|
fn parse_sourcemap_object(
  buf : BytesView,
  start : Int32,
  include_sources_content : Bool,
) -> (SourceMap, Int32) raise HermesError {
  let p = skip_ws(buf, start)
  let n = buf.length()
  if p >= n || buf[p].to_int() != 0x7B {
    raise InvalidArgument(message="expected '{' at root of SourceMap JSON")
  }

  let mut version = 3
  let mut has_version = false
  let mut file_name = ""
  let mut source_root = ""
  let mut sources_raw : Array[String] = []
  let mut sources_content : Array[String?] = []
  let mut names_list : Array[String] = []
  let mut mappings_raw_slice : BytesView? = None
  let mut mappings_escaped : String? = None
  let mut has_mappings = false
  let mut has_sections = false
  let sections_list : Array[(Int32, Int32, SourceMap)] = []
  let mut func_offsets : Map[Int32, Array[Int32]] = Map([])
  let mut fb_func_maps : Array[Array[FbFuncEntry]?] = []

  let mut i = skip_ws(buf, p + 1)
  if i < n && buf[i].to_int() == 0x7D {
    raise InvalidArgument(message="empty SourceMap JSON object")
  }

  while i < n {
    let (key, after_key) = parse_json_string(buf, i)
    i = skip_ws(buf, after_key)
    if i >= n || buf[i].to_int() != 0x3A {
      raise InvalidArgument(
        message="expected ':' after key '\{key}' in SourceMap JSON",
      )
    }
    i = skip_ws(buf, i + 1)

    if key == "version" {
      let (v, ni) = parse_json_int(buf, i)
      version = v
      has_version = true
      i = ni
    } else if key == "file" {
      if i < n && buf[i].to_int() == 0x6E {
        i = match_literal(buf, i, b"null")
      } else {
        let (s, ni) = parse_json_string(buf, i)
        file_name = s
        i = ni
      }
    } else if key == "sourceRoot" {
      if i < n && buf[i].to_int() == 0x6E {
        i = match_literal(buf, i, b"null")
      } else {
        let (s, ni) = parse_json_string(buf, i)
        source_root = s
        i = ni
      }
    } else if key == "sources" {
      let (arr, ni) = parse_string_array(buf, i)
      sources_raw = arr
      i = ni
    } else if key == "names" {
      let (arr, ni) = parse_string_array(buf, i)
      names_list = arr
      i = ni
    } else if key == "sourcesContent" {
      if include_sources_content {
        let (arr, ni) = parse_nullable_string_array(buf, i)
        sources_content = arr
        i = ni
      } else {
        i = skip_json_value(buf, i)
      }
    } else if key == "mappings" {
      has_mappings = true
      let (raw_slice, has_esc, ni) = parse_json_raw_string_slice(buf, i)
      if has_esc {
        let (unesc, _) = parse_json_string(buf, i)
        mappings_escaped = Some(unesc)
      } else {
        mappings_raw_slice = Some(raw_slice)
      }
      i = ni
    } else if key == "x_hermes_function_offsets" {
      let (fo, ni) = parse_hermes_func_offsets(buf, i)
      func_offsets = fo
      i = ni
    } else if key == "x_facebook_sources" {
      let (fb, ni) = parse_fb_sources(buf, i)
      fb_func_maps = fb
      i = ni
    } else if key == "sections" {
      has_sections = true
      if i >= n || buf[i].to_int() != 0x5B {
        raise InvalidArgument(
          message="expected '[' for sections in Indexed SourceMap",
        )
      }
      let mut si = skip_ws(buf, i + 1)
      if si < n && buf[si].to_int() == 0x5D {
        i = si + 1
      } else {
        while si < n {
          if buf[si].to_int() != 0x7B {
            raise InvalidArgument(message="expected '{' in SourceMap section")
          }
          let mut off_line = -1
          let mut off_col = -1
          let mut sub_map : SourceMap? = None
          let mut sj = skip_ws(buf, si + 1)
          while sj < n {
            let (sk, after_sk) = parse_json_string(buf, sj)
            sj = skip_ws(buf, after_sk)
            if sj >= n || buf[sj].to_int() != 0x3A {
              raise InvalidArgument(message="expected ':' in SourceMap section")
            }
            sj = skip_ws(buf, sj + 1)
            if sk == "offset" {
              let (ol, oc, nsj) = parse_section_offset(buf, sj)
              off_line = ol
              off_col = oc
              sj = nsj
            } else if sk == "map" {
              let (sm, nsj) = parse_sourcemap_object(
                buf, sj, include_sources_content,
              )
              sub_map = Some(sm)
              sj = nsj
            } else {
              sj = skip_json_value(buf, sj)
            }
            sj = skip_ws(buf, sj)
            if sj < n && buf[sj].to_int() == 0x2C {
              sj = skip_ws(buf, sj + 1)
              continue
            }
            if sj < n && buf[sj].to_int() == 0x7D {
              sj += 1
              break
            }
            raise InvalidArgument(
              message="expected ',' or '}' in SourceMap section",
            )
          }
          if off_line >= 0 && off_col >= 0 {
            if sub_map is Some(sm) {
              sections_list.push((off_line, off_col, sm))
            }
          }
          si = skip_ws(buf, sj)
          if si < n && buf[si].to_int() == 0x2C {
            si = skip_ws(buf, si + 1)
            continue
          }
          if si < n && buf[si].to_int() == 0x5D {
            i = si + 1
            break
          }
          raise InvalidArgument(
            message="expected ',' or ']' in SourceMap sections",
          )
        }
      }
    } else {
      i = skip_json_value(buf, i)
    }

    i = skip_ws(buf, i)
    if i < n && buf[i].to_int() == 0x2C {
      i = skip_ws(buf, i + 1)
      continue
    }
    if i < n && buf[i].to_int() == 0x7D {
      i += 1
      break
    }
    raise InvalidArgument(message="expected ',' or '}' in SourceMap JSON")
  }

  if has_version && version != 3 {
    raise InvalidArgument(
      message="unsupported SourceMap version \{version} (expected 3)",
    )
  }
  if has_mappings && has_sections {
    raise InvalidArgument(
      message="invalid SourceMap v3: cannot contain both 'mappings' and 'sections'",
    )
  }
  if !has_mappings && !has_sections {
    raise InvalidArgument(
      message="invalid SourceMap v3: missing 'mappings' or 'sections'",
    )
  }

  if has_sections {
    let merged_sources_raw : Array[String] = []
    let merged_sources_resolved : Array[String] = []
    let merged_content : Array[String?] = []
    let merged_names : Array[String] = []
    let merged_fb : Array[Array[FbFuncEntry]?] = []
    let merged_lines : Array[Array[MapSegment]] = []
    let merged_fo : Map[Int32, Array[Int32]] = Map([])
    let mut merged_total = 0
    let mut seq = 0

    for sec in sections_list {
      let (off_line, off_col, sm) = sec
      let src_base = merged_sources_raw.length()
      let name_base = merged_names.length()
      for k in 0..<sm.sources_raw.length() {
        merged_sources_raw.push(sm.sources_raw[k])
        merged_sources_resolved.push(sm.sources_resolved[k])
        merged_content.push(
          if k < sm.sources_content.length() {
            sm.sources_content[k]
          } else {
            None
          },
        )
        merged_fb.push(
          if k < sm.fb_func_maps.length() {
            sm.fb_func_maps[k]
          } else {
            None
          },
        )
      }
      for nm in sm.names_list {
        merged_names.push(nm)
      }
      for rel_line in 0..<sm.lines.length() {
        let dst_line = off_line + rel_line
        while merged_lines.length() <= dst_line {
          merged_lines.push([])
        }
        let col_shift = if rel_line == 0 { off_col } else { 0 }
        let dst_segs = merged_lines[dst_line]
        for seg in sm.lines[rel_line] {
          dst_segs.push({
            gen_col: seg.gen_col + col_shift,
            src_idx: if seg.src_idx >= 0 {
              seg.src_idx + src_base
            } else {
              -1
            },
            src_line: seg.src_line,
            src_col: seg.src_col,
            name_idx: if seg.name_idx >= 0 {
              seg.name_idx + name_base
            } else {
              -1
            },
            seq,
          })
          seq += 1
          merged_total += 1
        }
      }
      for seg_line, offs in sm.func_offsets {
        let dst_line = off_line + seg_line
        let col_shift = if seg_line == 0 { off_col } else { 0 }
        let target_arr = match merged_fo.get(dst_line) {
          Some(existing) => existing
          None => {
            let fresh : Array[Int32] = []
            merged_fo.set(dst_line, fresh)
            fresh
          }
        }
        for fo_val in offs {
          target_arr.push(fo_val + col_shift)
        }
        target_arr.sort()
      }
    }

    for line_segs in merged_lines {
      line_segs.sort_by(fn(a, c) {
        let cmp = a.gen_col.compare(c.gen_col)
        if cmp != 0 {
          cmp
        } else {
          a.seq.compare(c.seq)
        }
      })
    }

    return (
      {
        file_name,
        source_root_prefix: source_root,
        sources_raw: merged_sources_raw,
        sources_resolved: merged_sources_resolved,
        sources_content: merged_content,
        names_list: merged_names,
        lines: merged_lines,
        func_offsets: merged_fo,
        fb_func_maps: merged_fb,
        total_mappings: merged_total,
      },
      i,
    )
  }

  let sources_resolved : Array[String] = Array::makei(sources_raw.length(), fn(
    idx,
  ) {
    apply_source_root(source_root, sources_raw[idx])
  })
  let (decoded_lines, total_mappings) = match mappings_escaped {
    Some(unesc) => {
      let bytes = @utf8.encode(unesc)
      decode_mappings_bytes(bytes[:])
    }
    None =>
      match mappings_raw_slice {
        Some(raw) => decode_mappings_bytes(raw)
        None => ([], 0)
      }
  }

  (
    {
      file_name,
      source_root_prefix: source_root,
      sources_raw,
      sources_resolved,
      sources_content,
      names_list,
      lines: decoded_lines,
      func_offsets,
      fb_func_maps,
      total_mappings,
    },
    i,
  )
}

///|
/// Parse a UTF-8 SourceMap v3 / Indexed SourceMap / Hermes `.hbc.map` JSON buffer.
/// By default (`include_sources_content = false`), `sourcesContent` strings are skipped
/// zero-allocation so multi-MB `.hbc.map` files parse with minimal memory footprint.
pub fn SourceMap::parse_utf8(
  json_utf8 : BytesView,
  include_sources_content~ : Bool = false,
) -> SourceMap raise HermesError {
  let view = if json_utf8.length() >= 3 &&
    json_utf8[0].to_int() == 0xEF &&
    json_utf8[1].to_int() == 0xBB &&
    json_utf8[2].to_int() == 0xBF {
    json_utf8[3:]
  } else {
    json_utf8
  }
  let (sm, after_obj) = parse_sourcemap_object(view, 0, include_sources_content)
  let tail = skip_ws(view, after_obj)
  if tail != view.length() {
    raise InvalidArgument(
      message="trailing garbage after SourceMap JSON at offset \{tail}",
    )
  }
  sm
}

///|
/// Parse a `String` SourceMap v3 / Indexed SourceMap / Hermes `.hbc.map` JSON document.
pub fn SourceMap::parse(
  json : String,
  include_sources_content~ : Bool = false,
) -> SourceMap raise HermesError {
  let bytes = @utf8.encode(json)
  SourceMap::parse_utf8(bytes[:], include_sources_content~)
}

///|
pub fn SourceMap::file(self : SourceMap) -> String {
  self.file_name
}

///|
pub fn SourceMap::source_root(self : SourceMap) -> String {
  self.source_root_prefix
}

///|
/// Resolved `sources` array (`sourceRoot` applied).
pub fn SourceMap::sources(self : SourceMap) -> Array[String] {
  self.sources_resolved.copy()
}

///|
/// Raw `sources` array prior to `sourceRoot` prefixing.
pub fn SourceMap::raw_sources(self : SourceMap) -> Array[String] {
  self.sources_raw.copy()
}

///|
pub fn SourceMap::names(self : SourceMap) -> Array[String] {
  self.names_list.copy()
}

///|
/// Return embedded `sourcesContent[source_index]` when parsed with `include_sources_content=true`.
pub fn SourceMap::source_content(
  self : SourceMap,
  source_index : Int32,
) -> String? {
  if source_index >= 0 && source_index < self.sources_content.length() {
    self.sources_content[source_index]
  } else {
    None
  }
}

///|
/// Total number of decoded VLQ mapping segments across all generated lines.
pub fn SourceMap::mapping_count(self : SourceMap) -> Int32 {
  self.total_mappings
}

///|
fn lookup_fb_func_name(
  entries : Array[FbFuncEntry],
  src_line_0 : Int32,
  src_col_0 : Int32,
) -> String? {
  let n = entries.length()
  if n == 0 {
    return None
  }
  let mut lo = 0
  let mut hi = n
  while lo < hi {
    let mid = lo + (hi - lo) / 2
    let e = entries[mid]
    let le = e.line < src_line_0 || (e.line == src_line_0 && e.col <= src_col_0)
    if le {
      lo = mid + 1
    } else {
      hi = mid
    }
  }
  if lo == 0 {
    None
  } else {
    let name = entries[lo - 1].name
    if name == "" {
      None
    } else {
      Some(name)
    }
  }
}

///|
fn upper_bound_int(arr : Array[Int32], target : Int32) -> Int32 {
  let mut lo = 0
  let mut hi = arr.length()
  while lo < hi {
    let mid = lo + (hi - lo) / 2
    if arr[mid] <= target {
      lo = mid + 1
    } else {
      hi = mid
    }
  }
  lo
}

///|
fn SourceMap::lookup_internal(
  self : SourceMap,
  line : Int32,
  column : Int32,
  zero_based_column : Bool,
) -> (SourceLocation, String?)? {
  if line < 1 {
    return None
  }
  let gen_line_0 = line - 1
  if gen_line_0 >= self.lines.length() {
    return None
  }
  let gen_col_0 = if zero_based_column {
    if column < 0 {
      return None
    } else {
      column
    }
  } else if column < 1 {
    return None
  } else {
    column - 1
  }

  let segs = self.lines[gen_line_0]
  if segs.length() == 0 {
    return None
  }

  let mut lo = 0
  let mut hi = segs.length()
  while lo < hi {
    let mid = lo + (hi - lo) / 2
    if segs[mid].gen_col <= gen_col_0 {
      lo = mid + 1
    } else {
      hi = mid
    }
  }
  if lo == 0 {
    return None
  }
  let seg = segs[lo - 1]

  // Respect Hermes `x_hermes_function_offsets` boundaries so unmapped gaps at the start
  // of a function never bleed backward into the preceding function's last segment!
  if self.func_offsets.get(gen_line_0) is Some(foffs) {
    let ub = upper_bound_int(foffs, gen_col_0)
    if ub > 0 {
      let fn_start = foffs[ub - 1]
      if seg.gen_col < fn_start {
        return None
      }
    }
  }

  if seg.src_idx < 0 || seg.src_line < 0 || seg.src_col < 0 {
    return None
  }
  if seg.src_idx >= self.sources_resolved.length() {
    return None
  }

  let fb_name : String? = if seg.src_idx < self.fb_func_maps.length() {
    match self.fb_func_maps[seg.src_idx] {
      Some(entries) => lookup_fb_func_name(entries, seg.src_line, seg.src_col)
      Option::None => Option::None
    }
  } else {
    Option::None
  }

  let vlq_name : String? = if seg.name_idx >= 0 &&
    seg.name_idx < self.names_list.length() {
    let nm = self.names_list[seg.name_idx]
    if nm == "" {
      Option::None
    } else {
      Some(nm)
    }
  } else {
    Option::None
  }

  let chosen_name : String? = match vlq_name {
    Some(_) => vlq_name
    Option::None => fb_name
  }

  Some(
    (
      {
        source: self.sources_resolved[seg.src_idx],
        source_index: seg.src_idx,
        line: seg.src_line + 1,
        column: seg.src_col + 1,
        name: chosen_name,
      },
      fb_name,
    ),
  )
}

///|
/// Map a generated `(line, column)` pair back to its original `SourceLocation`:
/// - `line` is **1-based** (`>= 1`; for `.hbc.map`, segment ID `1` corresponds to `line = 1`).
/// - When `zero_based_column = false` (default, standard `file:line:col` JS stack frames),
///   `column` is **1-based** (`>= 1`).
/// - When `zero_based_column = true` (Hermes `address at app.hbc:1:<virtual_offset>`),
///   `column` is the **0-based** bytecode virtual offset (`>= 0`).
pub fn SourceMap::lookup(
  self : SourceMap,
  line : Int32,
  column : Int32,
  zero_based_column~ : Bool = false,
) -> SourceLocation? {
  match self.lookup_internal(line, column, zero_based_column) {
    Some((loc, _)) => Some(loc)
    None => None
  }
}

///|
/// Convenience wrapper mapping a Hermes `.hbc` 0-based `virtual_offset`
/// (from `address at bundle.hbc:<segment_id>:<virtual_offset>`, default `segment_id = 1`)
/// to its original `SourceLocation`.
pub fn SourceMap::lookup_hbc_offset(
  self : SourceMap,
  virtual_offset : Int32,
  segment_id~ : Int32 = 1,
) -> SourceLocation? {
  self.lookup(segment_id, virtual_offset, zero_based_column=true)
}

///|
fn decimal_bytes(view : BytesView) -> Int32? {
  if view.length() == 0 {
    return None
  }
  let mut n = 0
  for b in view {
    if !is_ascii_digit_byte(b.to_int()) {
      return None
    }
    n = n * 10 + (b.to_int() - 0x30)
  }
  Some(n)
}

///|
fn parse_trailing_line_col(loc_bytes : BytesView) -> (Int32, Int32)? {
  guard loc_bytes.length() >= 3 else { return None }
  let colon2 = match loc_bytes.rev_find(b":") {
    Some(i) => i
    None => return None
  }
  guard colon2 > 0 else { return None }
  let col_val = match decimal_bytes(loc_bytes[colon2 + 1:]) {
    Some(n) => n
    None => return None
  }
  let head = loc_bytes[:colon2]
  let colon1 = match head.rev_find(b":") {
    Some(i) => i
    None => return None
  }
  let line_val = match decimal_bytes(head[colon1 + 1:]) {
    Some(n) => n
    None => return None
  }
  guard line_val >= 1 else { return None }
  Some((line_val, col_val))
}

///|
fn find_subslice(hay : BytesView, pat : Bytes) -> Int32 {
  match hay.find(pat[:]) {
    Some(i) => i
    None => -1
  }
}

///|
fn has_byte_prefix(hay : BytesView, pat : Bytes) -> Bool {
  hay.has_prefix(pat[:])
}

///|
fn choose_symbolicated_fn_name(
  frame_fn : String,
  loc : SourceLocation,
  fb_name : String?,
  prefer_map_names : Bool,
) -> String {
  let is_anon = frame_fn == "" ||
    frame_fn == "anonymous" ||
    frame_fn.has_prefix("?anon_")
  if fb_name is Some(fbn) {
    if fbn != "" && fbn != "<global>" && (is_anon || prefer_map_names) {
      return fbn
    }
  }
  if (is_anon || prefer_map_names) &&
    loc.name is Some(nm) &&
    nm != "" &&
    nm != "<global>" {
    return nm
  }
  frame_fn
}

///|
fn SourceMap::symbolicate_frame_line(
  self : SourceMap,
  line_bytes : BytesView,
  prefer_map_names : Bool,
) -> String? {
  let n = line_bytes.length()
  let mut ws_end = 0
  while ws_end < n &&
        (
          line_bytes[ws_end].to_int() == 0x20 ||
          line_bytes[ws_end].to_int() == 0x09
        ) {
    ws_end += 1
  }
  let indent = @utf8.decode_lossy(line_bytes[0:ws_end])
  let body = line_bytes[ws_end:]

  // Style 1: V8 / Hermes `at ...` frame
  if has_byte_prefix(body, b"at ") {
    let rest = body[3:]
    let rlen = rest.length()
    if rlen == 0 {
      return None
    }
    let mut fn_name = ""
    let mut loc_part = rest
    if rest[rlen - 1].to_int() == 0x29 {
      if rest[0].to_int() == 0x28 {
        loc_part = rest[1:rlen - 1]
      } else {
        let open_idx = find_subslice(rest[0:rlen - 1], b" (")
        if open_idx >= 0 {
          fn_name = @utf8.decode_lossy(rest[0:open_idx])
          loc_part = rest[open_idx + 2:rlen - 1]
        } else {
          return None
        }
      }
    }

    let is_addr = has_byte_prefix(loc_part, b"address at ")
    let coord_slice = if is_addr { loc_part[11:] } else { loc_part }
    guard parse_trailing_line_col(coord_slice) is Some((ln, col)) else {
      return None
    }
    guard self.lookup_internal(ln, col, is_addr) is Some((loc, fb_name)) else {
      return None
    }
    let display_fn = choose_symbolicated_fn_name(
      fn_name, loc, fb_name, prefer_map_names,
    )
    if display_fn != "" {
      return Some(
        "\{indent}at \{display_fn} (\{loc.source}:\{loc.line}:\{loc.column})",
      )
    } else {
      return Some("\{indent}at \{loc.source}:\{loc.line}:\{loc.column}")
    }
  }

  // Style 2: Metro / JSC `fnName@file:line:col` or `fnName@address at file:1:voff`
  let at_idx = find_subslice(body, b"@")
  if at_idx >= 0 {
    let fn_slice = body[0:at_idx]
    for k in 0..<fn_slice.length() {
      let ch = fn_slice[k].to_int()
      if ch == 0x20 || ch == 0x3A {
        return None
      }
    }
    let fn_name = @utf8.decode_lossy(fn_slice)
    let loc_part = body[at_idx + 1:]
    let is_addr = has_byte_prefix(loc_part, b"address at ")
    let coord_slice = if is_addr { loc_part[11:] } else { loc_part }
    guard parse_trailing_line_col(coord_slice) is Some((ln, col)) else {
      return None
    }
    guard self.lookup_internal(ln, col, is_addr) is Some((loc, fb_name)) else {
      return None
    }
    let display_fn = choose_symbolicated_fn_name(
      fn_name, loc, fb_name, prefer_map_names,
    )
    return Some(
      "\{indent}\{display_fn}@\{loc.source}:\{loc.line}:\{loc.column}",
    )
  }

  None
}

///|
/// Rewrite a Hermes error / stack-trace string by mapping both Hermes bytecode virtual-offset
/// frames (`at fn (address at app.hbc:1:60)`) and standard source frames (`at fn (app.js:12:34)`,
/// `at app.js:12:34`, `fn@app.js:12:34`) back to `originalSource:line:column`.
///
/// Header lines, `[native code]` frames, and unmapped frames are preserved verbatim.
pub fn SourceMap::symbolicate_stack(
  self : SourceMap,
  stack : String,
  prefer_map_names~ : Bool = false,
) -> String {
  if stack == "" {
    return ""
  }
  let raw = @utf8.encode(stack)
  let view = raw[:]
  let n = view.length()
  let sb = StringBuilder()
  let mut line_start = 0
  let mut i = 0
  while i <= n {
    if i == n || view[i].to_int() == 0x0A {
      let has_cr = i > line_start && view[i - 1].to_int() == 0x0D
      let line_end = if has_cr { i - 1 } else { i }
      let line_slice = view[line_start:line_end]
      match self.symbolicate_frame_line(line_slice, prefer_map_names) {
        Some(rewritten) => sb.write_string(rewritten)
        None => sb.write_string(@utf8.decode_lossy(line_slice))
      }
      if has_cr {
        sb.write_char('\r')
      }
      if i < n {
        sb.write_char('\n')
      }
      line_start = i + 1
    }
    i += 1
  }
  sb.to_string()
}

///|
/// Symbolicate `HermesError::JsException(message~)` in-place via `SourceMap::symbolicate_stack`;
/// all non-JS `HermesError` variants are returned unchanged.
pub fn SourceMap::symbolicate_error(
  self : SourceMap,
  err : HermesError,
  prefer_map_names~ : Bool = false,
) -> HermesError {
  match err {
    JsException(message~) =>
      JsException(message=self.symbolicate_stack(message, prefer_map_names~))
    _ => err
  }
}
