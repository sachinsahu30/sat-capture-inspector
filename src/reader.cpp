#include "sat/reader.hpp"

namespace sat {

bool Reader::readU8(uint8_t& value) {
  if (remaining() < 1) return false;
  value = data_[offset_++];
  return true;
}

bool Reader::readU16(uint16_t& value) {
  if (remaining() < 2) return false;
  value = static_cast<uint16_t>(data_[offset_]) |
          static_cast<uint16_t>(data_[offset_ + 1] << 8);
  offset_ += 2;
  return true;
}

bool Reader::readU32(uint32_t& value) {
  if (remaining() < 4) return false;
  value = static_cast<uint32_t>(data_[offset_]) |
          (static_cast<uint32_t>(data_[offset_ + 1]) << 8) |
          (static_cast<uint32_t>(data_[offset_ + 2]) << 16) |
          (static_cast<uint32_t>(data_[offset_ + 3]) << 24);
  offset_ += 4;
  return true;
}

bool Reader::readBytes(size_t count, std::vector<uint8_t>& out) {
  if (remaining() < count) return false;
  out.assign(data_ + offset_, data_ + offset_ + count);
  offset_ += count;
  return true;
}

bool Reader::readString(size_t count, std::string& out) {
  if (remaining() < count) return false;
  out.assign(reinterpret_cast<const char*>(data_ + offset_), count);
  offset_ += count;
  return true;
}

bool Reader::skip(size_t count) {
  if (remaining() < count) return false;
  offset_ += count;
  return true;
}

}  // namespace sat
