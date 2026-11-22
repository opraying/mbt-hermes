#include "hermes_kit_abi.h"

int main(void) {
  return (int)(hk_abi_version() ^ hk_hbc_bytecode_version());
}
