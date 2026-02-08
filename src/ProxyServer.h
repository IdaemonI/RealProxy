#include <cstdint>
#include "Config.h"
#include "Socket.h"

namespace proxy {

class ProxyServer {
 public:
  explicit ProxyServer(Config cfg);
  void run();

 private:
  void accept_client();
  void make_listen_socket();

  Config cfg_;
  Socket listen_;
};

}  // namespace proxy