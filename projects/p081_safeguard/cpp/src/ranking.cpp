#include "app.hpp"

#include <algorithm>

namespace sg {
namespace ranking {

int compare_devices(const Device& left, const Device& right) {
    if (left.risk != right.risk) {
        return left.risk > right.risk ? -1 : 1;
    }
    if (left.trust != right.trust) {
        return left.trust < right.trust ? -1 : 1;
    }
    if (left.id != right.id) {
        return left.id < right.id ? -1 : 1;
    }
    return 0;
}

void sort_devices(std::vector<Device*>& devices) {
    std::sort(devices.begin(), devices.end(),
              [](const Device* left, const Device* right) {
                  return compare_devices(*left, *right) < 0;
              });
}

std::vector<Device*> top_devices(std::vector<Device*> devices, int limit) {
    sort_devices(devices);
    if (limit >= static_cast<int>(devices.size())) {
        return devices;
    }
    devices.resize(static_cast<std::size_t>(limit));
    return devices;
}

}
}
