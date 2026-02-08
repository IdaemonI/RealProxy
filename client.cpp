#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>
#include <cstring>
#include <iostream>

int main() {
  const char* server_ip = "127.0.0.1";
  const uint16_t server_port = 8080;

  // 1. socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    std::cerr << "socket error" << strerror(errno) << '\n';
    return 1;
  }

  // 2. server address
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(server_port);

  if (inet_pton(AF_INET, server_ip, &addr.sin_addr) <= 0) {
    std::cerr << "inet_pton error\n";
    close(sock);
    return 1;
  }

  // 3. connect
  if (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
    std::cerr << "connect error: " << strerror(errno) << '\n';
    close(sock);
    return 1;
  }

  std::cout << "Connected to server\n";

  // 4. send data
  std::string message = "hello from client\n";
  ssize_t sent = send(sock, message.data(), message.size(), 0);
  if (sent < 0) {
    std::cerr << "send error: " << strerror(errno) << '\n';
    close(sock);
    return 1;
  }

  // 5. receive response
  char buffer[1024];
  ssize_t received = recv(sock, buffer, sizeof(buffer) - 1, 0);
  if (received < 0) {
    std::cerr << "recv error" << strerror(errno) << '\n';
    close(sock);
    return 1;
  }

  buffer[received] = '\0';
  std::cout << "Server replied: " << buffer;

  // 6. close
  close(sock);
  return 0;
}