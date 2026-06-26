#ifndef SAT_PIPELINE_RUNNER_HPP_
#define SAT_PIPELINE_RUNNER_HPP_

#include <cstdint>
#include <vector>

#include "sat/catalog.hpp"
#include "sat/report.hpp"

namespace sat {
namespace pipeline {

uint32_t RunAnalysisPipeline(const Catalog& catalog,
                             const std::vector<TimelineBucket>& buckets);

}  // namespace pipeline
}  // namespace sat

#endif  // SAT_PIPELINE_RUNNER_HPP_
