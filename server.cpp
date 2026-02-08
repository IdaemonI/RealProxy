#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

int main() {
  const uint16_t port = 8080;

  // 1) Create listening socket
  int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    std::cerr << "socket error" << strerror(errno) << '\n';
    return 1;
  }

  // 2) Allow quick restart (avoid "Address already in use")
  int opt = 1;
  if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    std::cerr << "setsockopt(SO_REUSEADDR) error: " << strerror(errno) << '\n';
    close(listen_fd);
    return 1;
  }

  // 3) Bind to 0.0.0.0:port
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(port);

  if (bind(listen_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
    std::cerr << "bind error" << strerror(errno) << '\n';
    close(listen_fd);
    return 1;
  }

  // 4) Listen
  if (listen(listen_fd, /*backlog=*/128) < 0) {
    std::cerr << "listen error" << strerror(errno) << '\n';
    close(listen_fd);
    return 1;
  }

  std::cout << "Echo server listening on port" << port << '\n';

  while (true) {
    // 5) Accept client
    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);

    int client_fd = accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr),
                           &client_len);
    if (client_fd < 0) {
      if (errno == EINTR)
        continue;  // interrupted by signal, retry
      std::cerr << "accept error" << strerror(errno) << '\n';
      break;
    }

    char ip[INET_ADDRSTRLEN]{};
    inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
    std::cout << "Client connected: " << ip << ":"
              << ntohs(client_addr.sin_port) << '\n';

    // 6) Echo loop for this client
    char buf[4096];
    while (true) {
      ssize_t n = recv(client_fd, buf, sizeof(buf), 0);
      if (n > 0) {
        // send all bytes back (handle partial sends)
        size_t total_send = static_cast<size_t>(n);
        size_t total_sent = 0;
        while (total_sent < n) {
          ssize_t s =
              send(client_fd, buf + total_sent, total_send - total_sent, 0);
          if (s < 0) {
            if (errno == EINTR)
              continue;
            std::cerr << "send error: " << strerror(errno) << '\n';
            goto done_client;
          }
          total_sent += s;
        }
      } else if (n == 0) {
        // FIN: client closed gracefully
        std::cout << "Client disconnected (FIN)\n";
        break;
      } else {
        if (errno == EINTR)
          continue;
        std::cerr << "recv error: " << strerror(errno) << '\n';
        break;
      }
    }

  done_client:
    close(client_fd);
  }

  close(listen_fd);
  return 0;
}