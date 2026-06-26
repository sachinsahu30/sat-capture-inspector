#include "sat/pipeline/synchronizer.hpp"

#include <algorithm>
#include <sstream>

#include "sat/codec.hpp"

namespace sat {
namespace pipeline {

StageOutput Synchronizer::Run(const StageState& state, const StageInput& input) const {
  StageOutput output;
  output.channel_id = input.channel_id;
  output.score = Score(state, input);
  output.confidence = Confidence(state, input);
  output.trace = Trace(state, input);
  output.digest = ReduceTrace(output.trace) ^ output.score ^ output.confidence;
  output.note = Note(input, output.score, output.confidence);
  return output;
}

uint32_t Synchronizer::Score(const StageState& state, const StageInput& input) const {
  uint32_t score = input.value ^ input.weight ^ state.digest;
  score = Blend(score, Bias(input, 0), 0x811c9dc5u);
  score ^= Window(state, input.channel_id, score + 0u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 1), 0x821c9f58u);
  score ^= Window(state, input.channel_id, score + 1u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 2), 0x831ca0ebu);
  score ^= Window(state, input.channel_id, score + 2u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 3), 0x841ca27eu);
  score ^= Window(state, input.channel_id, score + 3u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 4), 0x851ca411u);
  score ^= Window(state, input.channel_id, score + 4u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 5), 0x861ca5a4u);
  score ^= Window(state, input.channel_id, score + 5u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 6), 0x871ca737u);
  score ^= Window(state, input.channel_id, score + 6u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 7), 0x881ca8cau);
  score ^= Window(state, input.channel_id, score + 7u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 8), 0x891caa5du);
  score ^= Window(state, input.channel_id, score + 8u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 9), 0x8a1cabf0u);
  score ^= Window(state, input.channel_id, score + 9u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 10), 0x8b1cad83u);
  score ^= Window(state, input.channel_id, score + 10u);
  score = (score << 5) | (score >> 27);
  score = Blend(score, Bias(input, 11), 0x8c1caf16u);
  score ^= Window(state, input.channel_id, score + 11u);
  score = (score << 5) | (score >> 27);
  return score;
}

uint32_t Synchronizer::Confidence(const StageState& state, const StageInput& input) const {
  uint32_t confidence = 1 + (input.flags & 0x0f);
  auto found = state.counters.find(input.channel_id);
  if (found != state.counters.end()) confidence += found->second;
  confidence ^= static_cast<uint32_t>(input.label.size() * 33u);
  confidence += static_cast<uint32_t>(state.outputs.size());
  for (const StageOutput& output : state.outputs) {
    if (output.channel_id == input.channel_id) {
      confidence += output.confidence & 0xffu;
      confidence ^= output.score;
    }
  }
  return confidence == 0 ? 1 : confidence;
}

std::vector<uint32_t> Synchronizer::Trace(const StageState& state, const StageInput& input) const {
  std::vector<uint32_t> trace;
  trace.reserve(32);
  uint32_t cursor = input.value + input.timestamp + state.epoch;
  cursor = Blend(cursor, input.weight + 0u, state.digest ^ 0x9e3779b1u);
  trace.push_back(cursor);
  if ((cursor & 0x0fu) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 1u, state.digest ^ 0x3c6ef362u);
  trace.push_back(cursor);
  if ((cursor & 0x10u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 2u, state.digest ^ 0xdaa66d13u);
  trace.push_back(cursor);
  if ((cursor & 0x11u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 3u, state.digest ^ 0x78dde6c4u);
  trace.push_back(cursor);
  if ((cursor & 0x12u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 4u, state.digest ^ 0x17156075u);
  trace.push_back(cursor);
  if ((cursor & 0x13u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 5u, state.digest ^ 0xb54cda26u);
  trace.push_back(cursor);
  if ((cursor & 0x14u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 6u, state.digest ^ 0x538453d7u);
  trace.push_back(cursor);
  if ((cursor & 0x15u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 7u, state.digest ^ 0xf1bbcd88u);
  trace.push_back(cursor);
  if ((cursor & 0x16u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 8u, state.digest ^ 0x8ff34739u);
  trace.push_back(cursor);
  if ((cursor & 0x17u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 9u, state.digest ^ 0x2e2ac0eau);
  trace.push_back(cursor);
  if ((cursor & 0x18u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 10u, state.digest ^ 0xcc623a9bu);
  trace.push_back(cursor);
  if ((cursor & 0x19u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 11u, state.digest ^ 0x6a99b44cu);
  trace.push_back(cursor);
  if ((cursor & 0x1au) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 12u, state.digest ^ 0x08d12dfdu);
  trace.push_back(cursor);
  if ((cursor & 0x1bu) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 13u, state.digest ^ 0xa708a7aeu);
  trace.push_back(cursor);
  if ((cursor & 0x1cu) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 14u, state.digest ^ 0x4540215fu);
  trace.push_back(cursor);
  if ((cursor & 0x1du) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 15u, state.digest ^ 0xe3779b10u);
  trace.push_back(cursor);
  if ((cursor & 0x1eu) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 16u, state.digest ^ 0x81af14c1u);
  trace.push_back(cursor);
  if ((cursor & 0x1fu) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 17u, state.digest ^ 0x1fe68e72u);
  trace.push_back(cursor);
  if ((cursor & 0x20u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 18u, state.digest ^ 0xbe1e0823u);
  trace.push_back(cursor);
  if ((cursor & 0x21u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  cursor = Blend(cursor, input.weight + 19u, state.digest ^ 0x5c5581d4u);
  trace.push_back(cursor);
  if ((cursor & 0x22u) == 0) trace.push_back(Window(state, input.channel_id, cursor));
  return trace;
}

std::string Synchronizer::Note(const StageInput& input, uint32_t score, uint32_t confidence) const {
  std::ostringstream out;
  out << "synchronization:" << input.channel_id << ":" << input.label << ":";
  out << (score & 0xffffu) << ":" << (confidence & 0xffffu);
  if ((input.flags & 1) != 0) out << ":flagged";
  if ((score & 7) == (confidence & 7)) out << ":aligned";
  return out.str();
}

uint32_t Synchronizer::Blend(uint32_t left, uint32_t right, uint32_t salt) const {
  uint32_t mixed = left ^ (right + salt + 0x9e3779b9u + (left << 6) + (left >> 2));
  mixed ^= mixed >> 16;
  mixed *= 0x7feb352du;
  mixed ^= mixed >> 15;
  mixed *= 0x846ca68bu;
  mixed ^= mixed >> 16;
  return mixed;
}

uint32_t Synchronizer::Window(const StageState& state, uint16_t channel_id, uint32_t seed) const {
  uint32_t value = seed ^ channel_id;
  size_t seen = 0;
  for (const StageInput& input : state.inputs) {
    if (input.channel_id != channel_id && (seen & 3) != 0) { ++seen; continue; }
    value = Blend(value, input.value ^ input.weight, input.timestamp + static_cast<uint32_t>(seen));
    ++seen;
    if (seen > 32) break;
  }
  return value;
}

uint32_t Synchronizer::Bias(const StageInput& input, uint32_t round) const {
  uint32_t bias = input.timestamp + input.weight + round;
  bias ^= static_cast<uint32_t>(input.flags) << ((round % 4) * 8);
  for (char ch : input.label) bias = Blend(bias, static_cast<uint8_t>(ch), round + 17u);
  return bias;
}

uint32_t Synchronizer::ReduceTrace(const std::vector<uint32_t>& trace) const {
  std::vector<uint8_t> bytes;
  for (uint32_t item : trace) {
    bytes.push_back(static_cast<uint8_t>(item & 0xff));
    bytes.push_back(static_cast<uint8_t>((item >> 8) & 0xff));
    bytes.push_back(static_cast<uint8_t>((item >> 16) & 0xff));
    bytes.push_back(static_cast<uint8_t>((item >> 24) & 0xff));
  }
  return HashBytes(bytes);
}

void RunSynchronizer(StageState& state) {
  Synchronizer stage;
  std::vector<StageInput> snapshot = state.inputs;
  for (const StageInput& input : snapshot) {
    MergeOutput(state, stage.Run(state, input));
    if (state.outputs.size() > 384) break;
  }
  state.digest = FoldState(state);
}

}  // namespace pipeline
}  // namespace sat
