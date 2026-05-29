#include "CheckEntry.hpp"

#include <sys/poll.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>

namespace plazza::utils {

CheckEntry::CheckEntry(const int fd) {
    _pfd.fd = fd;
    _pfd.events = POLLIN;
}

bool CheckEntry::run() {
    const int ret = poll(&_pfd, 1, 100);

    if (ret < 0) {
        if (errno == EINTR) {
            return false;
        }
        std::perror("poll failed");
        return false;
    }

    if (ret == 0) {
        return false;
    }

    if ((_pfd.revents & POLLIN) != 0) {
        return true;
    }
    return false;
}
}  // namespace plazza::utils
