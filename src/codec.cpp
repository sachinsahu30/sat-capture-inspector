#include "sat/codec.hpp"

#include <algorithm>

#include "sat/reader.hpp"

namespace sat {

uint32_t HashBytes(const std::vector<uint8_t>& bytes) {
  uint32_t hash = 2166136261u;
  for (uint8_t byte : bytes) {
    hash ^= byte;
    hash *= 16777619u;
  }
  return hash;
}

DecodedFrames FrameDecoder::decode(const uint8_t* data, size_t size) {
  Reader reader(data, size);
  DecodedFrames result;
  std::vector<uint8_t> history;
  uint8_t frame_count = 0;
  if (!reader.readU8(frame_count)) return result;
  for (uint8_t i = 0; i < frame_count && !reader.empty(); ++i) {
    uint8_t codec = 0;
    uint8_t flags = 0;
    uint16_t length = 0;
    uint32_t expected = 0;
    if (!reader.readU8(codec) || !reader.readU8(flags) ||
        !reader.readU16(length) || !reader.readU32(expected)) break;
    std::vector<uint8_t> payload;
    if (!reader.readBytes(length, payload)) break;
    std::vector<uint8_t> decoded;
    if (codec == 1) decoded = expandRle(payload);
    else if (codec == 2) decoded = applyDelta(payload, history);
    else if (codec == 3) decoded = copyDictionary(payload, history);
    else decoded = payload;
    if ((flags & 1) != 0 && !verify(decoded, expected)) continue;
    result.bytes.insert(result.bytes.end(), decoded.begin(), decoded.end());
    history.insert(history.end(), decoded.begin(), decoded.end());
    if (history.size() > 8192) history.erase(history.begin(), history.end() - 8192);
    if (result.bytes.size() > 32768) {
      result.bytes.resize(32768);
      break;
    }
  }
  result.digest = HashBytes(result.bytes);
  result.verified = !result.bytes.empty();
  return result;
}

std::vector<uint8_t> FrameDecoder::expandRle(const std::vector<uint8_t>& payload) {
  std::vector<uint8_t> out;
  for (size_t i = 0; i + 1 < payload.size(); i += 2) {
    out.insert(out.end(), payload[i], payload[i + 1]);
    if (out.size() > 8192) { out.resize(8192); break; }
  }
  return out;
}

std::vector<uint8_t> FrameDecoder::applyDelta(
    const std::vector<uint8_t>& payload, const std::vector<uint8_t>& history) {
  std::vector<uint8_t> out;
  uint8_t acc = history.empty() ? 0 : history.back();
  for (size_t i = 0; i < payload.size(); ++i) {
    uint8_t op = payload[i];
    if ((op & 0x80) == 0) {
      acc = static_cast<uint8_t>(acc + op);
      out.push_back(acc);
    } else if ((op & 0xf0) == 0x90 && i + 1 < payload.size()) {
      uint8_t span = static_cast<uint8_t>((op & 0x0f) + 1);
      uint8_t seed = payload[++i];
      for (uint8_t n = 0; n < span; ++n) {
        acc = static_cast<uint8_t>(acc ^ seed ^ n);
        out.push_back(acc);
      }
    } else {
      acc = static_cast<uint8_t>(acc - (op & 0x3f));
      out.push_back(acc);
    }
    if (out.size() > 8192) break;
  }
  return out;
}

std::vector<uint8_t> FrameDecoder::copyDictionary(
    const std::vector<uint8_t>& payload, const std::vector<uint8_t>& history) {
  std::vector<uint8_t> out;
  for (size_t i = 0; i < payload.size(); ++i) {
    uint8_t op = payload[i];
    if ((op & 0x80) == 0 || history.empty()) { out.push_back(op); continue; }
    if (i + 1 >= payload.size()) break;
    uint8_t distance = payload[++i];
    uint8_t count = static_cast<uint8_t>((op & 0x1f) + 1);
    if (distance == 0) continue;
    size_t start = history.size() - std::min<size_t>(distance, history.size());
    for (uint8_t n = 0; n < count; ++n) {
      out.push_back(history[start + n]);
      if (out.size() > 8192) return out;
    }
  }
  return out;
}

bool FrameDecoder::verify(const std::vector<uint8_t>& payload, uint32_t expected) {
  std::vector<uint8_t> window(payload.begin(), payload.begin() + std::min<size_t>(64, payload.size()));
  return (HashBytes(window) & 0xffffu) == (expected & 0xffffu);
}

}  // namespace sat
