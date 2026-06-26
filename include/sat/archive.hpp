#ifndef SAT_ARCHIVE_HPP_
#define SAT_ARCHIVE_HPP_

#include <cstdint>
#include <string>
#include <vector>

namespace sat {

struct Channel {
  uint16_t id = 0;
  uint16_t name_id = 0;
  uint16_t unit_id = 0;
  uint8_t flags = 0;
  std::string name;
  std::string unit;
};

struct Sample {
  uint16_t channel_id = 0;
  uint32_t timestamp = 0;
  uint8_t codec = 0;
  uint8_t flags = 0;
  std::vector<uint8_t> payload;
  std::vector<uint8_t> decoded;
};

struct Note {
  uint16_t key_id = 0;
  uint16_t value_id = 0;
  uint8_t flags = 0;
  std::string key;
  std::string value;
};

struct SignalArchive {
  uint16_t version = 0;
  uint16_t flags = 0;
  std::vector<std::string> dictionary;
  std::vector<Channel> channels;
  std::vector<Sample> samples;
  std::vector<Note> notes;
  std::vector<uint8_t> active_rule;
  uint32_t digest = 0;
};

class ArchiveParser {
 public:
  SignalArchive parse(const uint8_t* data, size_t size);
 private:
  bool parseDictionary(class Reader& reader, SignalArchive& archive, uint32_t length);
  bool parseChannel(class Reader& reader, SignalArchive& archive, uint32_t length);
  bool parseSample(class Reader& reader, SignalArchive& archive, uint32_t length);
  bool parseRule(class Reader& reader, SignalArchive& archive, uint32_t length);
  bool parseNote(class Reader& reader, SignalArchive& archive, uint32_t length);
  void finalize(SignalArchive& archive);
};

}  // namespace sat

#endif  // SAT_ARCHIVE_HPP_
