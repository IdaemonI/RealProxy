#include "Net.h"

#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>
#include "Socket.h"

namespace proxy {

Socket connect_upstream(const std::string host, uint16_t port) {
  addrinfo hints{};
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = IPPROTO_TCP;

  const std::string port_str = std::to_string(port);

  addrinfo* res = nullptr;
  int rc = ::getaddrinfo(host.c_str(), port_str.c_str(), &hints, &res);
  if (rc != 0) {
    std::cerr << "getaddrinfo error: " << ::gai_strerror(rc) << "\n";
    return Socket();
  }

  Socket out;
  for (addrinfo* p = res; p != nullptr; p = p->ai_next) {
    int fd = ::socket(p->ai_family, p->ai_socktype, p->ai_protocol);
    if (fd < 0)
      continue;

    if (::connect(fd, p->ai_addr, p->ai_addrlen) == 0) {
      out = Socket(fd);
      break;
    }

    ::close(fd);
  }

  ::freeaddrinfo(res);

  if (!out.valid())
    std::cerr << "connect_upstream failed: " << host << ":" << port << " ("
              << ::strerror(errno) << ")\n";
  return out;
}

}  // namespace proxy