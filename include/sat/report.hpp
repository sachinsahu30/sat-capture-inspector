#ifndef SAT_REPORT_HPP_
#define SAT_REPORT_HPP_

#include <cstdint>
#include <string>
#include <vector>

#include "sat/archive.hpp"
#include "sat/catalog.hpp"

namespace sat {

struct TimelineBucket { uint32_t start = 0; uint32_t end = 0; uint32_t count = 0; uint32_t bytes = 0; uint32_t digest = 0; };
struct DiagnosticReport { std::vector<std::string> lines; uint32_t digest = 0; };
struct CompactBlock { uint16_t channel_id = 0; uint32_t base_time = 0; uint32_t digest = 0; std::vector<uint8_t> payload; };

class TimelineBuilder {
 public:
  std::vector<TimelineBucket> build(const SignalArchive& archive, uint32_t width) const;
  uint32_t summarize(const std::vector<TimelineBucket>& buckets) const;
};

class ReportBuilder {
 public:
  DiagnosticReport build(const SignalArchive& archive, const Catalog& catalog) const;
  std::string renderText(const DiagnosticReport& report) const;
};

class Compactor {
 public:
  std::vector<CompactBlock> compact(const SignalArchive& archive, const Catalog& catalog) const;
  std::vector<uint8_t> serialize(const std::vector<CompactBlock>& blocks) const;
};

}  // namespace sat

#endif  // SAT_REPORT_HPP_
