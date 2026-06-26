#ifndef SAT_PIPELINE_SYNCHRONIZER_HPP_
#define SAT_PIPELINE_SYNCHRONIZER_HPP_

#include <cstdint>
#include <string>
#include <vector>

#include "sat/pipeline/state.hpp"

namespace sat {
namespace pipeline {

class Synchronizer {
 public:
  StageOutput Run(const StageState& state, const StageInput& input) const;
  uint32_t Score(const StageState& state, const StageInput& input) const;
  uint32_t Confidence(const StageState& state, const StageInput& input) const;
  std::vector<uint32_t> Trace(const StageState& state, const StageInput& input) const;
  std::string Note(const StageInput& input, uint32_t score, uint32_t confidence) const;

 private:
  uint32_t Blend(uint32_t left, uint32_t right, uint32_t salt) const;
  uint32_t Window(const StageState& state, uint16_t channel_id, uint32_t seed) const;
  uint32_t Bias(const StageInput& input, uint32_t round) const;
  uint32_t ReduceTrace(const std::vector<uint32_t>& trace) const;
};

void RunSynchronizer(StageState& state);

}  // namespace pipeline
}  // namespace sat

#endif  // SAT_PIPELINE_SYNCHRONIZER_HPP_
