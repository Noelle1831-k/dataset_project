#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::size() const { return items_.size(); }

bool Registry::contains(const string& id) const { return items_.count(id) != 0; }

const Device* Registry::find(const string& id) const {
    const auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

Device* Registry::findMutable(const string& id) {
    const auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

void Registry::put(const Device& device) { items_[device.id] = device; }

bool Registry::erase(const string& id) { return items_.erase(id) != 0; }

void Registry::restore(const Device& device) { items_[device.id] = device; }

vector<Device> Registry::all() const {
    vector<Device> devices;
    devices.reserve(items_.size());
    for (const auto& item : items_) {
        devices.push_back(item.second);
    }
    return devices;
}

StatusCounts Registry::statusCounts() const {
    StatusCounts counts;
    for (const auto& item : items_) {
        const string& status = item.second.status;
        if (status == "active") counts.active += 1;
        else if (status == "quarantined") counts.quarantined += 1;
        else if (status == "offline") counts.offline += 1;
    }
    return counts;
}
