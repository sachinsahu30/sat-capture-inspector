#ifndef SAT_RECOVERY_HPP_
#define SAT_RECOVERY_HPP_

#include <cstddef>
#include <cstdint>
#include <vector>

#include "sat/archive.hpp"

namespace sat {

struct RecoveryHint { uint32_t offset = 0; uint16_t channel_id = 0; uint8_t confidence = 0; uint8_t action = 0; };
struct RecoveryPlan { std::vector<RecoveryHint> hints; uint32_t digest = 0; };

class RecoveryScanner {
 public:
  RecoveryPlan inspect(const uint8_t* data, size_t size, const SignalArchive& archive) const;
  std::vector<Sample> synthesize(const RecoveryPlan& plan, const SignalArchive& archive) const;
 private:
  RecoveryHint classify(const uint8_t* data, size_t size, size_t offset) const;
};

}  // namespace sat

#endif  // SAT_RECOVERY_HPP_
