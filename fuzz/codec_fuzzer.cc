#include <cstddef>
#include <cstdint>

#include "sat/codec.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  sat::FrameDecoder decoder;
  sat::DecodedFrames frames = decoder.decode(data, size);
  if (frames.bytes.size() > 16384) return 0;
  return 0;
}
