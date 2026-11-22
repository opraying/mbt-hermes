///|
/// Structured error raised by fallible `HermesRuntime` operations.
#derive(Eq, Debug)
pub(all) suberror HermesError {
  /// Uncaught JavaScript exception or syntax/compile error (carries full `.stack` when present).
  JsException(message~ : String)
  /// Runtime accessed from a thread other than the thread that created it.
  OwnerThreadViolation(message~ : String)
  /// Runtime or Value handle has already been closed/released.
  Closed(message~ : String)
  /// Corrupted or version-incompatible `.hbc` bytecode buffer.
  InvalidBytecode(message~ : String)
  /// Value conversion mismatch (e.g. `to_double()` called on an `Object`).
  TypeError(message~ : String)
  /// Invalid API argument (e.g. foreign handle from another `Runtime` or out-of-bounds buffer).
  InvalidArgument(message~ : String)
  /// Out-of-memory or VM initialization failure.
  OutOfMemory(message~ : String)
  /// Capability not compiled into the linked `hermes-kit` slice (e.g. `CdpSession` on a non-`-dbg` release slice).
  Unsupported(message~ : String)
}

///|
pub extend HermesError with Eq::{equal, not_equal}

///|
pub extend HermesError with @debug.Debug::{to_repr}

///|
pub impl Show for HermesError with output(self, logger) {
  match self {
    JsException(message~) => logger.write_string("HermesError::JsException: \{message}")
    OwnerThreadViolation(message~) =>
      logger.write_string("HermesError::OwnerThreadViolation: \{message}")
    Closed(message~) => logger.write_string("HermesError::Closed: \{message}")
    InvalidBytecode(message~) =>
      logger.write_string("HermesError::InvalidBytecode: \{message}")
    TypeError(message~) => logger.write_string("HermesError::TypeError: \{message}")
    InvalidArgument(message~) =>
      logger.write_string("HermesError::InvalidArgument: \{message}")
    OutOfMemory(message~) => logger.write_string("HermesError::OutOfMemory: \{message}")
    Unsupported(message~) => logger.write_string("HermesError::Unsupported: \{message}")
  }
}

///|
pub extend HermesError with Show::{output, to_string}

///|
/// Extract the human-readable error message (including JS stack trace for `JsException`).
pub fn HermesError::message(self : HermesError) -> String {
  match self {
    JsException(message~)
    | OwnerThreadViolation(message~)
    | Closed(message~)
    | InvalidBytecode(message~)
    | TypeError(message~)
    | InvalidArgument(message~)
    | OutOfMemory(message~)
    | Unsupported(message~) => message
  }
}

///|
fn status_to_error(code : Int, msg : String) -> HermesError {
  match code {
    1 => InvalidArgument(message=msg)
    2 => JsException(message=msg)
    3 => OwnerThreadViolation(message=msg)
    4 => Closed(message=msg)
    5 => OutOfMemory(message=msg)
    6 => InvalidBytecode(message=msg)
    7 => TypeError(message=msg)
    8 => Unsupported(message=msg)
    _ => JsException(message=msg)
  }
}
