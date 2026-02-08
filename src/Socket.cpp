#include "Socket.h"

#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <utility>

namespace proxy {

Socket::Socket(int fd) noexcept : fd_(fd) {}

Socket::~Socket() noexcept {
  reset();
}

Socket::Socket(Socket&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}

Socket& Socket::operator=(Socket&& other) noexcept {
  if (this != &other) {
    reset();
    fd_ = std::exchange(other.fd_, -1);
  }
  return *this;
}

ssize_t Socket::read(void* buf, size_t len) {
  return ::recv(fd_, buf, len, 0);
}
ssize_t Socket::write(void* buf, size_t len) {
  return ::send(fd_, buf, len, 0);
}

int Socket::fd() const noexcept {
  return fd_;
}

bool Socket::valid() const noexcept {
  return fd_ >= 0;
}

void Socket::reset(int new_fd) noexcept {
  if (fd_ >= 0)
    ::close(fd_);
  fd_ = new_fd;
}

}  // namespace proxy