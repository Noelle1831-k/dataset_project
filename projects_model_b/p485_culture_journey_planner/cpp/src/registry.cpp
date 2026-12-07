#include "common.hpp"
using namespace std;
namespace engine {
bool regAdd(Registry &registry, const Site &site) {
    if (registry.sites.find(site.sid) != registry.sites.end()) {
        return false;
    }
    registry.sites.emplace(site.sid, site);
    return true;
}
Site *regFind(Registry &registry, const string &sid) {
    auto found = registry.sites.find(sid);
    return found == registry.sites.end() ? nullptr : &found->second;
}
const Site *regFind(const Registry &registry, const string &sid) {
    auto found = registry.sites.find(sid);
    return found == registry.sites.end() ? nullptr : &found->second;
}
bool regRemove(Registry &registry, const string &sid) {
    return registry.sites.erase(sid) > 0;
}
vector<Site> regItems(const Registry &registry) {
    vector<Site> result;
    result.reserve(registry.sites.size());
    for (const auto &entry : registry.sites) {
        result.push_back(entry.second);
    }
    return result;
}
size_t regSize(const Registry &registry) {
    return registry.sites.size();
}
Snapshot regSnapshot(const Registry &registry) {
    return Snapshot(registry.sites.begin(), registry.sites.end());
}
void regRestore(Registry &registry, const Snapshot &snapshot) {
    registry.sites = snapshot;
}
}
