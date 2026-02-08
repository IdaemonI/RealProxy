#include <cstddef>
#include "Socket.h"

namespace proxy {

class Connection {
 public:
  Connection(Socket client, Socket upstream);
  void run();

 private:
  Socket client_;
  Socket upstream_;
};

}  // namespace proxy
