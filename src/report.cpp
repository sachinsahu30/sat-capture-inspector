#include "sat/report.hpp"

#include <algorithm>
#include <sstream>

#include "sat/codec.hpp"

namespace sat {

std::vector<TimelineBucket> TimelineBuilder::build(const SignalArchive& archive, uint32_t width) const {
  std::vector<TimelineBucket> buckets;
  uint32_t bucket_width = width == 0 ? 60 : width;
  for (const Sample& sample : archive.samples) {
    uint32_t start = (sample.timestamp / bucket_width) * bucket_width;
    auto found = std::find_if(buckets.begin(), buckets.end(), [start](const TimelineBucket& b) { return b.start == start; });
    if (found == buckets.end()) {
      TimelineBucket bucket;
      bucket.start = start;
      bucket.end = start + bucket_width - 1;
      buckets.push_back(bucket);
      found = buckets.end() - 1;
    }
    found->count += 1;
    found->bytes += static_cast<uint32_t>(sample.decoded.size());
    found->digest ^= HashBytes(sample.decoded);
  }
  std::sort(buckets.begin(), buckets.end(), [](const TimelineBucket& a, const TimelineBucket& b) { return a.start < b.start; });
  return buckets;
}

uint32_t TimelineBuilder::summarize(const std::vector<TimelineBucket>& buckets) const {
  std::vector<uint8_t> bytes;
  for (const TimelineBucket& bucket : buckets) {
    bytes.push_back(static_cast<uint8_t>(bucket.start & 0xff));
    bytes.push_back(static_cast<uint8_t>(bucket.count & 0xff));
    bytes.push_back(static_cast<uint8_t>(bucket.bytes & 0xff));
    bytes.push_back(static_cast<uint8_t>(bucket.digest & 0xff));
  }
  return HashBytes(bytes);
}

DiagnosticReport ReportBuilder::build(const SignalArchive& archive, const Catalog& catalog) const {
  DiagnosticReport report;
  report.lines.push_back("Signal Archive Report");
  report.lines.push_back("version=" + std::to_string(archive.version));
  report.lines.push_back("channels=" + std::to_string(archive.channels.size()));
  report.lines.push_back("samples=" + std::to_string(archive.samples.size()));
  for (const CatalogEntry& entry : catalog.entries) {
    report.lines.push_back(entry.name + " [" + entry.unit + "] samples=" + std::to_string(entry.sample_count) + " bytes=" + std::to_string(entry.byte_count));
  }
  std::vector<uint8_t> bytes;
  for (const std::string& line : report.lines) bytes.insert(bytes.end(), line.begin(), line.end());
  report.digest = HashBytes(bytes);
  return report;
}

std::string ReportBuilder::renderText(const DiagnosticReport& report) const {
  std::ostringstream out;
  for (const std::string& line : report.lines) out << line << "\n";
  out << "digest=" << report.digest << "\n";
  return out.str();
}

std::vector<CompactBlock> Compactor::compact(const SignalArchive& archive, const Catalog&) const {
  std::vector<CompactBlock> blocks;
  for (const Sample& sample : archive.samples) {
    CompactBlock block;
    block.channel_id = sample.channel_id;
    block.base_time = sample.timestamp;
    block.payload = sample.decoded.empty() ? sample.payload : sample.decoded;
    if (block.payload.size() > 4096) block.payload.resize(4096);
    block.digest = HashBytes(block.payload);
    blocks.push_back(block);
  }
  return blocks;
}

std::vector<uint8_t> Compactor::serialize(const std::vector<CompactBlock>& blocks) const {
  std::vector<uint8_t> out = {'S','A','T','C'};
  for (const CompactBlock& block : blocks) {
    out.push_back(static_cast<uint8_t>(block.channel_id & 0xff));
    out.push_back(static_cast<uint8_t>(block.base_time & 0xff));
    out.push_back(static_cast<uint8_t>(block.digest & 0xff));
    out.insert(out.end(), block.payload.begin(), block.payload.end());
    if (out.size() > 65536) { out.resize(65536); break; }
  }
  return out;
}

}  // namespace sat
