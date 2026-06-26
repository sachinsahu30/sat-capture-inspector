#ifndef SAT_CATALOG_HPP_
#define SAT_CATALOG_HPP_

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "sat/archive.hpp"

namespace sat {

struct CatalogEntry {
  uint16_t channel_id = 0;
  std::string name;
  std::string unit;
  uint32_t first_timestamp = 0;
  uint32_t last_timestamp = 0;
  uint32_t sample_count = 0;
  uint32_t byte_count = 0;
  uint32_t flags = 0;
};

struct Catalog {
  std::vector<CatalogEntry> entries;
  std::map<std::string, uint16_t> aliases;
  uint32_t digest = 0;
};

class CatalogBuilder {
 public:
  Catalog build(const SignalArchive& archive) const;
  const CatalogEntry* find(const Catalog& catalog, uint16_t channel_id) const;
 private:
  void merge(CatalogEntry& entry, const Sample& sample) const;
  std::string nameFor(const SignalArchive& archive, uint16_t channel_id) const;
  std::string unitFor(const SignalArchive& archive, uint16_t channel_id) const;
};

}  // namespace sat

#endif  // SAT_CATALOG_HPP_
