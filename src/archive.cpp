#include "sat/archive.hpp"

#include <algorithm>

#include "sat/catalog.hpp"
#include "sat/codec.hpp"
#include "sat/pipeline/runner.hpp"
#include "sat/query.hpp"
#include "sat/reader.hpp"
#include "sat/recovery.hpp"
#include "sat/report.hpp"
#include "sat/rules.hpp"

namespace sat {
namespace {

constexpr uint32_t kMagic = 0x31544153u;  // SAT1

std::string Resolve(const SignalArchive& archive, uint16_t id) {
  if (id >= archive.dictionary.size()) return {};
  return archive.dictionary[id];
}

}  // namespace

SignalArchive ArchiveParser::parse(const uint8_t* data, size_t size) {
  SignalArchive archive;
  Reader reader(data, size);
  uint32_t magic = 0;
  uint16_t section_count = 0;
  if (!reader.readU32(magic) || magic != kMagic) return archive;
  if (!reader.readU16(archive.version) || !reader.readU16(archive.flags) || !reader.readU16(section_count)) return archive;
  for (uint16_t i = 0; i < section_count && !reader.empty(); ++i) {
    uint8_t type = 0;
    uint8_t flags = 0;
    uint32_t length = 0;
    if (!reader.readU8(type) || !reader.readU8(flags) || !reader.readU32(length)) break;
    size_t end = reader.position() + length;
    if (end < reader.position() || end > size) break;
    bool ok = false;
    if (type == 1) ok = parseDictionary(reader, archive, length);
    else if (type == 2) ok = parseChannel(reader, archive, length);
    else if (type == 3) ok = parseSample(reader, archive, length);
    else if (type == 4) ok = parseRule(reader, archive, length);
    else if (type == 5) ok = parseNote(reader, archive, length);
    if (!ok && end >= reader.position()) reader.skip(end - reader.position());
    (void)flags;
  }
  finalize(archive);
  return archive;
}

bool ArchiveParser::parseDictionary(Reader& reader, SignalArchive& archive, uint32_t length) {
  size_t end = reader.position() + length;
  uint8_t count = 0;
  if (!reader.readU8(count)) return false;
  for (uint8_t i = 0; i < count && reader.position() < end; ++i) {
    uint8_t len = 0;
    std::string value;
    if (!reader.readU8(len) || reader.position() + len > end || !reader.readString(len, value)) return false;
    archive.dictionary.push_back(value);
  }
  return reader.skip(end - reader.position());
}

bool ArchiveParser::parseChannel(Reader& reader, SignalArchive& archive, uint32_t length) {
  size_t end = reader.position() + length;
  Channel channel;
  if (!reader.readU16(channel.id) || !reader.readU16(channel.name_id) || !reader.readU16(channel.unit_id) || !reader.readU8(channel.flags)) return false;
  channel.name = Resolve(archive, channel.name_id);
  channel.unit = Resolve(archive, channel.unit_id);
  archive.channels.push_back(channel);
  return reader.skip(end - reader.position());
}

bool ArchiveParser::parseSample(Reader& reader, SignalArchive& archive, uint32_t length) {
  size_t end = reader.position() + length;
  Sample sample;
  uint16_t payload_len = 0;
  if (!reader.readU16(sample.channel_id) || !reader.readU32(sample.timestamp) || !reader.readU8(sample.codec) || !reader.readU8(sample.flags) || !reader.readU16(payload_len)) return false;
  if (reader.position() + payload_len > end) return false;
  if (!reader.readBytes(payload_len, sample.payload)) return false;
  FrameDecoder decoder;
  DecodedFrames decoded = decoder.decode(sample.payload.data(), sample.payload.size());
  sample.decoded = decoded.bytes;
  if (!archive.active_rule.empty() && (sample.flags & 0x20) != 0) {
    RuleEngine rules;
    RuleResult result = rules.run(archive.active_rule.data(), archive.active_rule.size(), sample.decoded.data(), sample.decoded.size());
    sample.decoded = result.tape;
  }
  archive.samples.push_back(sample);
  return reader.skip(end - reader.position());
}

bool ArchiveParser::parseRule(Reader& reader, SignalArchive& archive, uint32_t length) {
  uint16_t program_len = 0;
  if (!reader.readU16(program_len) || program_len + 2u > length) return false;
  if (!reader.readBytes(program_len, archive.active_rule)) return false;
  return reader.skip(length - 2u - program_len);
}

bool ArchiveParser::parseNote(Reader& reader, SignalArchive& archive, uint32_t length) {
  size_t end = reader.position() + length;
  Note note;
  if (!reader.readU16(note.key_id) || !reader.readU16(note.value_id) || !reader.readU8(note.flags)) return false;
  note.key = Resolve(archive, note.key_id);
  note.value = Resolve(archive, note.value_id);
  archive.notes.push_back(note);
  return reader.skip(end - reader.position());
}

void ArchiveParser::finalize(SignalArchive& archive) {
  std::sort(archive.samples.begin(), archive.samples.end(), [](const Sample& a, const Sample& b) {
    if (a.channel_id != b.channel_id) return a.channel_id < b.channel_id;
    return a.timestamp < b.timestamp;
  });
  std::vector<uint8_t> bytes;
  for (const Sample& sample : archive.samples) {
    bytes.push_back(static_cast<uint8_t>(sample.channel_id & 0xff));
    bytes.push_back(static_cast<uint8_t>(sample.timestamp & 0xff));
    bytes.insert(bytes.end(), sample.decoded.begin(), sample.decoded.end());
  }
  CatalogBuilder catalogs;
  Catalog catalog = catalogs.build(archive);
  TimelineBuilder timelines;
  std::vector<TimelineBucket> buckets = timelines.build(archive, 60);
  ReportBuilder reports;
  DiagnosticReport report = reports.build(archive, catalog);
  Compactor compactor;
  std::vector<CompactBlock> compacted = compactor.compact(archive, catalog);
  archive.digest = HashBytes(bytes) ^ catalog.digest ^ timelines.summarize(buckets) ^ report.digest ^ HashBytes(compactor.serialize(compacted));
  archive.digest ^= pipeline::RunAnalysisPipeline(catalog, buckets);
  if (!archive.active_rule.empty()) {
    QueryEngine queries;
    QueryPlan plan = queries.parsePlan(archive.active_rule.data(), archive.active_rule.size());
    QueryResult result = queries.execute(archive, catalog, plan);
    archive.digest ^= result.digest ^ result.scanned ^ result.rejected;
  }
}

}  // namespace sat
