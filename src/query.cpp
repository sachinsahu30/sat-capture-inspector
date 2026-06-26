#include "sat/query.hpp"

#include "sat/codec.hpp"
#include "sat/reader.hpp"

namespace sat {

QueryPlan QueryEngine::parsePlan(const uint8_t* data, size_t size) const {
  Reader reader(data, size);
  QueryPlan plan;
  uint8_t count = 0;
  if (!reader.readU16(plan.channel_hint) || !reader.readU32(plan.start) || !reader.readU32(plan.end) || !reader.readU8(count)) return plan;
  for (uint8_t i = 0; i < count && !reader.empty(); ++i) {
    QueryPredicate pred;
    if (!reader.readU8(pred.field) || !reader.readU8(pred.op) || !reader.readU32(pred.value)) break;
    plan.predicates.push_back(pred);
  }
  return plan;
}

QueryResult QueryEngine::execute(const SignalArchive& archive, const Catalog& catalog, const QueryPlan& plan) const {
  QueryResult result;
  std::vector<uint8_t> bytes;
  CatalogBuilder builder;
  for (const Sample& sample : archive.samples) {
    result.scanned += 1;
    const CatalogEntry* entry = builder.find(catalog, sample.channel_id);
    if (!matches(sample, entry, plan)) { result.rejected += 1; continue; }
    result.samples.push_back(&sample);
    bytes.push_back(static_cast<uint8_t>(sample.channel_id & 0xff));
    bytes.push_back(static_cast<uint8_t>(sample.timestamp & 0xff));
    bytes.insert(bytes.end(), sample.decoded.begin(), sample.decoded.end());
  }
  result.digest = HashBytes(bytes);
  return result;
}

bool QueryEngine::matches(const Sample& sample, const CatalogEntry* entry, const QueryPlan& plan) const {
  if (plan.channel_hint != 0xffffu && sample.channel_id != plan.channel_hint) return false;
  if (sample.timestamp < plan.start || sample.timestamp > plan.end) return false;
  for (const QueryPredicate& pred : plan.predicates) if (!eval(sample, entry, pred)) return false;
  return true;
}

bool QueryEngine::eval(const Sample& sample, const CatalogEntry* entry, const QueryPredicate& pred) const {
  uint32_t actual = 0;
  if (pred.field == 0) actual = sample.timestamp;
  else if (pred.field == 1) actual = static_cast<uint32_t>(sample.decoded.size());
  else if (pred.field == 2) actual = sample.flags;
  else if (pred.field == 3 && entry != nullptr) actual = entry->sample_count;
  else if (pred.field == 4 && entry != nullptr) actual = entry->byte_count;
  if (pred.op == 0) return actual == pred.value;
  if (pred.op == 1) return actual != pred.value;
  if (pred.op == 2) return actual < pred.value;
  if (pred.op == 3) return actual <= pred.value;
  if (pred.op == 4) return actual > pred.value;
  if (pred.op == 5) return actual >= pred.value;
  return (actual & pred.value) == pred.value;
}

}  // namespace sat
