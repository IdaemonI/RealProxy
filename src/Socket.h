#pragma once
#include <unistd.h>
#include <cstddef>
namespace proxy {

class Socket {
 public:
  Socket() noexcept = default;
  explicit Socket(int fd) noexcept;

  ~Socket() noexcept;

  Socket(Socket&&) noexcept;
  Socket& operator=(Socket&&) noexcept;

  Socket(const Socket&) = delete;
  Socket operator=(const Socket&) = delete;

  bool valid() const noexcept;
  int fd() const noexcept;

  ssize_t read(void* buf, size_t len);
  ssize_t write(void* buf, size_t len);

  void reset(int new_fd = -1) noexcept;

 private:
  int fd_ = -1;
};

}  // namespace proxy
