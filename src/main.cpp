#include "ProxyServer.h"

int main() {
  proxy::Config cfg;
  proxy::ProxyServer proxy = proxy::ProxyServer(cfg);
  proxy.run();
}