#include "sat/pipeline/state.hpp"

#include "sat/codec.hpp"

namespace sat {
namespace pipeline {

StageState BuildInitialState(const Catalog& catalog, const std::vector<TimelineBucket>& buckets) {
  StageState state;
  for (const CatalogEntry& entry : catalog.entries) {
    StageInput input;
    input.channel_id = entry.channel_id;
    input.timestamp = entry.first_timestamp;
    input.weight = entry.sample_count + entry.byte_count;
    input.value = entry.flags ^ entry.last_timestamp;
    input.flags = static_cast<uint8_t>(entry.flags & 0xff);
    input.label = entry.name;
    state.inputs.push_back(input);
    state.counters[entry.channel_id] = entry.sample_count;
  }
  for (const TimelineBucket& bucket : buckets) {
    StageInput input;
    input.channel_id = static_cast<uint16_t>(bucket.digest & 0xffffu);
    input.timestamp = bucket.start;
    input.weight = bucket.count + bucket.bytes;
    input.value = bucket.digest ^ bucket.end;
    input.flags = static_cast<uint8_t>(bucket.digest & 0xff);
    input.label = "bucket";
    state.inputs.push_back(input);
  }
  state.epoch = static_cast<uint32_t>(state.inputs.size());
  state.digest = FoldState(state);
  return state;
}

uint32_t FoldState(const StageState& state) {
  std::vector<uint8_t> bytes;
  bytes.push_back(static_cast<uint8_t>(state.epoch & 0xff));
  for (const StageInput& input : state.inputs) {
    bytes.push_back(static_cast<uint8_t>(input.channel_id & 0xff));
    bytes.push_back(static_cast<uint8_t>(input.timestamp & 0xff));
    bytes.push_back(static_cast<uint8_t>(input.weight & 0xff));
    bytes.push_back(static_cast<uint8_t>(input.value & 0xff));
    bytes.push_back(input.flags);
    bytes.insert(bytes.end(), input.label.begin(), input.label.end());
  }
  for (const StageOutput& output : state.outputs) {
    bytes.push_back(static_cast<uint8_t>(output.channel_id & 0xff));
    bytes.push_back(static_cast<uint8_t>(output.score & 0xff));
    bytes.push_back(static_cast<uint8_t>(output.confidence & 0xff));
    bytes.push_back(static_cast<uint8_t>(output.digest & 0xff));
    for (uint32_t item : output.trace) bytes.push_back(static_cast<uint8_t>(item & 0xff));
    bytes.insert(bytes.end(), output.note.begin(), output.note.end());
  }
  return HashBytes(bytes);
}

void MergeOutput(StageState& state, const StageOutput& output) {
  state.outputs.push_back(output);
  state.counters[output.channel_id] += output.confidence + 1;
  state.digest ^= output.digest + output.score + output.confidence;
  if (state.outputs.size() > 768) state.outputs.erase(state.outputs.begin());
}

}  // namespace pipeline
}  // namespace sat
