#include "common.hpp"

using namespace std;

namespace engine {

Device *registryGet(Registry &reg, const string &devId) {
    unordered_map<string, Device>::iterator it = reg.index.find(devId);
    if (it == reg.index.end()) {
        return nullptr;
    }
    return &it->second;
}

bool registryHas(const Registry &reg, const string &devId) {
    return reg.index.find(devId) != reg.index.end();
}

void registryAdd(Registry &reg, const Device &device) {
    reg.index[device.devId] = device;
    reg.enrolled += 1;
}

bool registryRemove(Registry &reg, const string &devId) {
    if (reg.index.erase(devId) == 0) {
        return false;
    }
    reg.removed += 1;
    return true;
}

void registryRestore(Registry &reg, const Device &device) {
    reg.index[device.devId] = device;
}

vector<Device> registryOrdered(const Registry &reg) {
    vector<string> ids;
    ids.reserve(reg.index.size());
    for (const auto &entry : reg.index) {
        ids.push_back(entry.first);
    }
    std::sort(ids.begin(), ids.end());
    vector<Device> rows;
    rows.reserve(ids.size());
    for (size_t index = 0; index < ids.size(); index += 1) {
        rows.push_back(reg.index.at(ids[index]));
    }
    return rows;
}

i64 registryTotalThreats(const Registry &reg) {
    i64 total = 0;
    for (const auto &entry : reg.index) {
        total += entry.second.threats;
    }
    return total;
}

i64 registryBlocked(const Registry &reg) {
    i64 blocked = 0;
    for (const auto &entry : reg.index) {
        blocked += entry.second.blocked;
    }
    return blocked;
}

}  // namespace engine
