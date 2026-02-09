#include <cstddef>
#include <vector>

namespace proxy {

class Buffer {
 public:
  Buffer(size_t capacity = 64 * 1024);

  size_t readable_bytes() const;
  size_t writable_bytes() const;

  const char* read_ptr() const;
  char* write_ptr();

  void has_written(size_t n);
  void has_read(size_t n);

  bool empty() const;
  bool full() const;

 private:
  std::vector<char> data_;
  size_t read_pos_;
  size_t write_pos_;
};

}  // namespace proxy