#pragma once
#include <cstdint>
#include <string>
#include "Socket.h"

namespace proxy {

Socket connect_upstream(const std::string host, uint16_t port);

}