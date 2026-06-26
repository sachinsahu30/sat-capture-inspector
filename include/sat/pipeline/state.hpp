#ifndef SAT_PIPELINE_STATE_HPP_
#define SAT_PIPELINE_STATE_HPP_

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "sat/catalog.hpp"
#include "sat/report.hpp"

namespace sat {
namespace pipeline {

struct StageInput {
  uint16_t channel_id = 0;
  uint32_t timestamp = 0;
  uint32_t weight = 0;
  uint32_t value = 0;
  uint8_t flags = 0;
  std::string label;
};

struct StageOutput {
  uint16_t channel_id = 0;
  uint32_t score = 0;
  uint32_t confidence = 0;
  uint32_t digest = 0;
  std::vector<uint32_t> trace;
  std::string note;
};

struct StageState {
  std::vector<StageInput> inputs;
  std::vector<StageOutput> outputs;
  std::map<uint16_t, uint32_t> counters;
  uint32_t epoch = 0;
  uint32_t digest = 2166136261u;
};

StageState BuildInitialState(const Catalog& catalog, const std::vector<TimelineBucket>& buckets);
uint32_t FoldState(const StageState& state);
void MergeOutput(StageState& state, const StageOutput& output);

}  // namespace pipeline
}  // namespace sat

#endif  // SAT_PIPELINE_STATE_HPP_
