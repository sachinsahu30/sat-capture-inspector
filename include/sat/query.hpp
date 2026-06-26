#ifndef SAT_QUERY_HPP_
#define SAT_QUERY_HPP_

#include <cstddef>
#include <cstdint>
#include <vector>

#include "sat/archive.hpp"
#include "sat/catalog.hpp"

namespace sat {

struct QueryPredicate { uint8_t field = 0; uint8_t op = 0; uint32_t value = 0; };
struct QueryPlan { uint16_t channel_hint = 0xffffu; uint32_t start = 0; uint32_t end = 0xffffffffu; std::vector<QueryPredicate> predicates; };
struct QueryResult { std::vector<const Sample*> samples; uint32_t scanned = 0; uint32_t rejected = 0; uint32_t digest = 0; };

class QueryEngine {
 public:
  QueryPlan parsePlan(const uint8_t* data, size_t size) const;
  QueryResult execute(const SignalArchive& archive, const Catalog& catalog, const QueryPlan& plan) const;
 private:
  bool matches(const Sample& sample, const CatalogEntry* entry, const QueryPlan& plan) const;
  bool eval(const Sample& sample, const CatalogEntry* entry, const QueryPredicate& pred) const;
};

}  // namespace sat

#endif  // SAT_QUERY_HPP_
