#include "sat/catalog.hpp"

#include <algorithm>

#include "sat/codec.hpp"

namespace sat {

Catalog CatalogBuilder::build(const SignalArchive& archive) const {
  Catalog catalog;
  for (const Sample& sample : archive.samples) {
    auto found = std::find_if(catalog.entries.begin(), catalog.entries.end(),
                              [&sample](const CatalogEntry& e) { return e.channel_id == sample.channel_id; });
    if (found == catalog.entries.end()) {
      CatalogEntry entry;
      entry.channel_id = sample.channel_id;
      entry.name = nameFor(archive, sample.channel_id);
      entry.unit = unitFor(archive, sample.channel_id);
      entry.first_timestamp = sample.timestamp;
      entry.last_timestamp = sample.timestamp;
      merge(entry, sample);
      catalog.entries.push_back(entry);
    } else {
      merge(*found, sample);
    }
  }
  std::sort(catalog.entries.begin(), catalog.entries.end(), [](const CatalogEntry& a, const CatalogEntry& b) {
    if (a.name != b.name) return a.name < b.name;
    return a.channel_id < b.channel_id;
  });
  std::vector<uint8_t> bytes;
  for (const CatalogEntry& entry : catalog.entries) {
    catalog.aliases[entry.name] = entry.channel_id;
    bytes.push_back(static_cast<uint8_t>(entry.channel_id & 0xff));
    bytes.push_back(static_cast<uint8_t>(entry.sample_count & 0xff));
    bytes.push_back(static_cast<uint8_t>(entry.byte_count & 0xff));
    bytes.insert(bytes.end(), entry.name.begin(), entry.name.end());
    bytes.insert(bytes.end(), entry.unit.begin(), entry.unit.end());
  }
  catalog.digest = HashBytes(bytes);
  return catalog;
}

const CatalogEntry* CatalogBuilder::find(const Catalog& catalog, uint16_t channel_id) const {
  for (const CatalogEntry& entry : catalog.entries) if (entry.channel_id == channel_id) return &entry;
  return nullptr;
}

void CatalogBuilder::merge(CatalogEntry& entry, const Sample& sample) const {
  entry.first_timestamp = std::min(entry.first_timestamp, sample.timestamp);
  entry.last_timestamp = std::max(entry.last_timestamp, sample.timestamp);
  entry.sample_count += 1;
  entry.byte_count += static_cast<uint32_t>(sample.decoded.size());
  entry.flags |= sample.flags;
}

std::string CatalogBuilder::nameFor(const SignalArchive& archive, uint16_t channel_id) const {
  for (const Channel& channel : archive.channels) if (channel.id == channel_id) return channel.name.empty() ? "channel-" + std::to_string(channel.id) : channel.name;
  return "orphan-" + std::to_string(channel_id);
}

std::string CatalogBuilder::unitFor(const SignalArchive& archive, uint16_t channel_id) const {
  for (const Channel& channel : archive.channels) if (channel.id == channel_id) return channel.unit;
  return {};
}

}  // namespace sat
