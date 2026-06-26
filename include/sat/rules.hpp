#ifndef SAT_RULES_HPP_
#define SAT_RULES_HPP_

#include <cstddef>
#include <cstdint>
#include <vector>

namespace sat {

struct RuleResult {
  std::vector<uint8_t> tape;
  uint32_t checksum = 2166136261u;
  uint8_t status = 0;
  bool accepted = true;
};

class RuleEngine {
 public:
  RuleResult run(const uint8_t* program, size_t program_size,
                 const uint8_t* input, size_t input_size);
 private:
  void mix(std::vector<uint8_t>& tape, uint8_t base, uint8_t span);
};

}  // namespace sat

#endif  // SAT_RULES_HPP_
