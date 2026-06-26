#include <cstddef>
#include <cstdint>

#include "sat/archive.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  sat::ArchiveParser parser;
  sat::SignalArchive archive = parser.parse(data, size);
  if (archive.samples.size() > 512) return 0;
  return 0;
}
