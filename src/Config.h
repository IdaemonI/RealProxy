#include <cstdint>
#include <string>

namespace proxy {

struct Config {
  std::string listen_host = "0.0.0.0";
  uint16_t listen_port = 8080;
  std::string upstream_host = "127.0.0.1";
  uint16_t upstream_port = 9000;
};

}  // namespace proxy