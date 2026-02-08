#include "io.h"
#include <sys/socket.h>
#include <unistd.h>
#include <array>
#include <atomic>
#include <cerrno>
#include <cstddef>

namespace proxy {

bool write_all(int fd,
               const char* data,
               size_t len,
               const std::atomic<bool>& stop) {
  size_t off = 0;
  while (off < len && !stop.load(std::memory_order_relaxed)) {
    ssize_t n = ::send(fd, data + off, len - off, MSG_NOSIGNAL);
    if (n > 0) {
      off += static_cast<size_t>(n);
      continue;
    }
    if (n < 0 && errno == EINTR)
      continue;
    return false;
  }
  return off == len;
}

void pump(int from_fd, int to_fd, std::atomic<bool>& stop) {
  std::array<char, 16 * 1024> buf{};

  while (!stop.load(std::memory_order_relaxed)) {
    ssize_t n = ::read(from_fd, buf.data(), buf.size());
    if (n > 0) {
      if (!write_all(to_fd, buf.data(), static_cast<size_t>(n), stop)) {
        stop.store(true, std::memory_order_relaxed);
        return;
      }
      continue;
    }
    if (n == 0) {
      ::shutdown(to_fd, SHUT_WR);
      return;
    }

    if (errno == EINTR)
      continue;

    stop.store(true, std::memory_order_relaxed);
    return;
  }
}

}  // namespace proxy
