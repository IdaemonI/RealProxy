#include "Buffer.h"
#include <cstddef>

namespace proxy {

Buffer::Buffer(size_t capacity) {
  data_.reserve(capacity);
}

size_t Buffer::readable_bytes() const {
  return write_pos_ - read_pos_;
}

size_t Buffer::writable_bytes() const {
  return data_.size() - write_pos_;
}

const char* Buffer::read_ptr() const {
  return data_.data() + read_pos_;
}

char* Buffer::write_ptr() {
  return data_.data() + write_pos_;
}

void Buffer::has_written(size_t n) {
  write_pos_ += n;
}

void Buffer::has_read(size_t n) {
  read_pos_ += n;
}

bool Buffer::empty() const {
  return read_pos_ == write_pos_;
}

bool Buffer::full() const {
  return write_pos_ == data_.size();
}

}  // namespace proxy