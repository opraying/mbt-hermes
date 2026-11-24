///|
test "AddonError and NapiValType parity helpers" {
  let te : AddonError = TypeError(message="bad type")
  let re : AddonError = RangeError(message="bad range")
  let er : AddonError = Error(message="boom")
  assert_eq(te.code(), 1)
  assert_eq(re.code(), 2)
  assert_eq(er.code(), 3)
  assert_eq(te.domain(), "NapiAddon")
  assert_eq(te.message(), "bad type")
  assert_eq(te.to_string(), "TypeError: bad type")
  assert_eq(re.to_string(), "RangeError: bad range")
  assert_eq(er.to_string(), "Error: boom")
  assert_true(te == TypeError(message="bad type"))
  assert_true(te != re)
  ignore(te.to_repr())

  let vt : NapiValType = Object
  assert_eq(vt.to_string(), "object")
  assert_true(vt == NapiValType::Object)
  ignore(vt.to_repr())
}
