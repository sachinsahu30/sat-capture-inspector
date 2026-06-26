#include <algorithm>
#include <cstddef>
#include <cstdint>

#include "sat/rules.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size < 2) return 0;
  size_t split = std::min<size_t>(data[0], size - 1);
  const uint8_t* program = data + 1;
  size_t program_size = split;
  const uint8_t* input = data + 1 + split;
  size_t input_size = size - 1 - split;
  sat::RuleEngine engine;
  sat::RuleResult result = engine.run(program, program_size, input, input_size);
  if (result.checksum == 0x5a17a11u) return 0;
  return 0;
}
