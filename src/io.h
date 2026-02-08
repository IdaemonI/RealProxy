#include <atomic>
#include <cstddef>

namespace proxy {

bool write_all(int fd,
               const char* data,
               size_t len,
               const std::atomic<bool>& stop);

void pump(int from_fd, int to_fd, std::atomic<bool>& stop);
}  // namespace proxy