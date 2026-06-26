#ifndef SAT_READER_HPP_
#define SAT_READER_HPP_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sat {

class Reader {
 public:
  Reader(const uint8_t* data, size_t size) : data_(data), size_(size) {}
  bool empty() const { return offset_ >= size_; }
  size_t position() const { return offset_; }
  size_t remaining() const { return offset_ <= size_ ? size_ - offset_ : 0; }
  bool readU8(uint8_t& value);
  bool readU16(uint16_t& value);
  bool readU32(uint32_t& value);
  bool readBytes(size_t count, std::vector<uint8_t>& out);
  bool readString(size_t count, std::string& out);
  bool skip(size_t count);
 private:
  const uint8_t* data_ = nullptr;
  size_t size_ = 0;
  size_t offset_ = 0;
};

}  // namespace sat

#endif  // SAT_READER_HPP_
