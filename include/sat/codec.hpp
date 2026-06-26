#ifndef SAT_CODEC_HPP_
#define SAT_CODEC_HPP_

#include <cstddef>
#include <cstdint>
#include <vector>

namespace sat {

struct DecodedFrames {
  std::vector<uint8_t> bytes;
  uint32_t digest = 0;
  bool verified = false;
};

class FrameDecoder {
 public:
  DecodedFrames decode(const uint8_t* data, size_t size);
 private:
  std::vector<uint8_t> expandRle(const std::vector<uint8_t>& payload);
  std::vector<uint8_t> applyDelta(const std::vector<uint8_t>& payload,
                                  const std::vector<uint8_t>& history);
  std::vector<uint8_t> copyDictionary(const std::vector<uint8_t>& payload,
                                      const std::vector<uint8_t>& history);
  bool verify(const std::vector<uint8_t>& payload, uint32_t expected);
};

uint32_t HashBytes(const std::vector<uint8_t>& bytes);

}  // namespace sat

#endif  // SAT_CODEC_HPP_
