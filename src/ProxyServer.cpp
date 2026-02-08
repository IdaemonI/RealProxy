#include "ProxyServer.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>
#include "Connection.h"
#include "Net.h"
#include "Socket.h"

namespace proxy {

ProxyServer::ProxyServer(Config cfg) : cfg_(cfg) {}

void ProxyServer::run() {
  make_listen_socket();
  accept_client();
}

void ProxyServer::make_listen_socket() {
  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0)
    throw std::runtime_error(std::string("socket: ") + ::strerror(errno));
  listen_ = Socket(fd);

  int opt = 1;
  if (::setsockopt(listen_.fd(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) <
      0)
    throw std::runtime_error(std::string("setsockopt: ") + ::strerror(errno));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  int pton_rc =
      ::inet_pton(addr.sin_family, cfg_.listen_host.c_str(), &addr.sin_addr);
  if (pton_rc != 1) {
    if (pton_rc == 0)
      throw std::runtime_error("inet_pton: invalid listen_host");
    throw std::runtime_error(std::string("inet_pton: ") + ::strerror(errno));
  }
  addr.sin_port = ::htons(cfg_.listen_port);

  if (::bind(listen_.fd(), reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) <
      0)
    throw std::runtime_error(std::string("bind: ") + ::strerror(errno));

  if (::listen(listen_.fd(), 128) < 0)
    throw std::runtime_error(std::string("listen: ") + ::strerror(errno));
}

void ProxyServer::accept_client() {
  while (true) {
    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);

    int cfd = ::accept(listen_.fd(), reinterpret_cast<sockaddr*>(&client_addr),
                       &client_len);
    if (cfd < 0) {
      if (errno == EINTR)
        continue;
      std::cerr << "accept error: " << strerror(errno) << '\n';
      continue;
    }

    Socket client(cfd);

    char ip[INET_ADDRSTRLEN]{};
    ::inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
    std::cout << "Client connected: " << ip << ":"
              << ::ntohs(client_addr.sin_port) << '\n';

    Socket upstream = connect_upstream(cfg_.upstream_host, cfg_.upstream_port);
    if (!upstream.valid())
      continue;

    std::thread([c = std::move(client), u = std::move(upstream)]() mutable {
      Connection(std::move(c), std::move(u)).run();
    }).detach();
  }
}
}  // namespace proxy
