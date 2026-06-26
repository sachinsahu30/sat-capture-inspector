#include "sat/rules.hpp"

#include <algorithm>
#include <array>

#include "sat/codec.hpp"

namespace sat {

RuleResult RuleEngine::run(const uint8_t* program, size_t program_size,
                           const uint8_t* input, size_t input_size) {
  RuleResult result;
  result.tape.assign(input, input + input_size);
  if (result.tape.empty()) result.tape.push_back(0);
  std::array<uint8_t*, 8> bookmarks{};
  uint8_t reg = 0;
  size_t pc = 0;
  uint16_t budget = 512;
  while (pc < program_size && budget-- > 0) {
    uint8_t op = program[pc++];
    switch (op & 0xf0) {
      case 0x00: reg = static_cast<uint8_t>(reg + (op & 0x0f)); break;
      case 0x10: reg = static_cast<uint8_t>(reg ^ (op & 0x0f)); break;
      case 0x20: if (pc < program_size) result.tape.push_back(static_cast<uint8_t>(program[pc++] + reg)); break;
      case 0x30: if (!result.tape.empty()) result.tape[(reg + op) % result.tape.size()] ^= static_cast<uint8_t>(op + reg); break;
      case 0x40: if (pc < program_size && !result.tape.empty()) reg = result.tape[program[pc++] % result.tape.size()]; break;
      case 0x50: if (pc < program_size) mix(result.tape, program[pc++], static_cast<uint8_t>((op & 0x0f) + 1)); break;
      case 0x60: if (pc < program_size) { uint8_t jump = program[pc++] & 0x3f; if ((reg & 3) == (op & 3) && jump < pc) pc -= jump; } break;
      case 0x70: std::reverse(result.tape.begin(), result.tape.end()); break;
      case 0x80: if (result.tape.size() > 1) result.tape.erase(result.tape.begin() + (reg % result.tape.size())); break;
      case 0x90: result.checksum ^= HashBytes(result.tape); break;
      case 0xa0: result.accepted = (HashBytes(result.tape) & 0xffu) != (op & 0x0f); break;
      case 0xb0: if (!result.tape.empty()) bookmarks[op & 7] = &result.tape[(reg + op) % result.tape.size()]; break;
      case 0xc0: if (pc < program_size) result.tape.insert(result.tape.end(), (program[pc++] & 0x1f) + 1, reg); break;
      case 0xd0: if (bookmarks[op & 7] != nullptr && (result.checksum & 7) == (op & 7)) *bookmarks[op & 7] = static_cast<uint8_t>(reg ^ result.status); break;
      case 0xf0: result.status = op; result.checksum ^= reg; return result;
      default: reg = static_cast<uint8_t>((reg << 1) | (op & 1)); break;
    }
    if (result.tape.size() > 8192) result.tape.resize(8192);
  }
  result.checksum ^= HashBytes(result.tape);
  return result;
}

void RuleEngine::mix(std::vector<uint8_t>& tape, uint8_t base, uint8_t span) {
  if (tape.empty()) return;
  size_t start = base % tape.size();
  for (uint8_t i = 0; i < span; ++i) {
    size_t at = (start + i) % tape.size();
    size_t prev = at == 0 ? tape.size() - 1 : at - 1;
    tape[at] = static_cast<uint8_t>(tape[at] ^ tape[prev] ^ span);
  }
}

}  // namespace sat
