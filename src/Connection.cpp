#include "Connection.h"
#include <sys/socket.h>
#include <unistd.h>
#include <atomic>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <thread>
#include <utility>
#include "io.h"

namespace proxy {
Connection::Connection(Socket client, Socket upstream)
    : client_(std::move(client)), upstream_(std::move(upstream)) {}

void Connection::run() {
  if (!client_.valid() || !upstream_.valid()) {
    std::cerr << "Connection::run called with invalid sockets\n";
    return;
  }

  std::atomic<bool> stop{false};

  // rewatch lecture about lambdas
  std::thread t1([&] { proxy::pump(client_.fd(), upstream_.fd(), stop); });
  std::thread t2([&] { proxy::pump(upstream_.fd(), client_.fd(), stop); });

  t1.join();
  t2.join();

  // Optional: be polite on shutdown (not required for v0, but ok)
  // ::shutdown(client_.fd(), SHUT_RDWR);
  // ::shutdown(upstream_.fd(), SHUT_RDWR);
}
}  // namespace proxy