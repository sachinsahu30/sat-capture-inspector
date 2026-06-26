#include "sat/recovery.hpp"

#include "sat/codec.hpp"

namespace sat {

RecoveryPlan RecoveryScanner::inspect(const uint8_t* data, size_t size, const SignalArchive& archive) const {
  RecoveryPlan plan;
  for (size_t offset = 0; offset < size; offset += 7) {
    RecoveryHint hint = classify(data, size, offset);
    if (hint.confidence == 0) continue;
    if (!archive.channels.empty()) hint.channel_id = archive.channels[hint.channel_id % archive.channels.size()].id;
    plan.hints.push_back(hint);
    if (plan.hints.size() > 128) break;
  }
  std::vector<uint8_t> bytes;
  for (const RecoveryHint& hint : plan.hints) {
    bytes.push_back(static_cast<uint8_t>(hint.offset & 0xff));
    bytes.push_back(static_cast<uint8_t>(hint.channel_id & 0xff));
    bytes.push_back(hint.confidence);
    bytes.push_back(hint.action);
  }
  plan.digest = HashBytes(bytes);
  return plan;
}

std::vector<Sample> RecoveryScanner::synthesize(const RecoveryPlan& plan, const SignalArchive& archive) const {
  std::vector<Sample> samples;
  for (const RecoveryHint& hint : plan.hints) {
    Sample sample;
    sample.channel_id = hint.channel_id;
    sample.timestamp = hint.offset;
    sample.flags = hint.confidence;
    sample.codec = hint.action & 3;
    sample.payload = {hint.action, hint.confidence};
    sample.decoded = sample.payload;
    if (!archive.active_rule.empty()) sample.decoded.insert(sample.decoded.end(), archive.active_rule.begin(), archive.active_rule.end());
    samples.push_back(sample);
  }
  return samples;
}

RecoveryHint RecoveryScanner::classify(const uint8_t* data, size_t size, size_t offset) const {
  RecoveryHint hint;
  hint.offset = static_cast<uint32_t>(offset);
  if (offset >= size) return hint;
  uint8_t head = data[offset];
  uint8_t tail = data[(offset + 3) % size];
  hint.channel_id = static_cast<uint16_t>((head << 3) ^ tail);
  hint.action = static_cast<uint8_t>((head & 0xf0) | (tail & 0x0f));
  if (head == 'S' || head == 0x03 || (head & 0x80) != 0) hint.confidence = static_cast<uint8_t>((head ^ tail) | 1);
  return hint;
}

}  // namespace sat
