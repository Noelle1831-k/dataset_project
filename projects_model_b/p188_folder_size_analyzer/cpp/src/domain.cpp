#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool dom_alerting(const Folder& folder) {
    return folder.size >= kAlertBytes;
}

Status dom_check_linkage(const Registry& registry, const string& fid,
                         const string& parent) {
    if (parent == kRoot) {
        return Status::Ok;
    }
    if (parent == fid) {
        return Status::Cycle;
    }
    if (reg_lookup(registry, parent) == nullptr) {
        return Status::NotFound;
    }
    string node = parent;
    int hops = 0;
    while (node != kRoot) {
        const Folder* entry = reg_lookup(registry, node);
        if (entry == nullptr) {
            return Status::Ok;
        }
        if (entry->parent == fid) {
            return Status::Cycle;
        }
        node = entry->parent;
        ++hops;
        if (hops > kMaxDepth) {
            return Status::Cycle;
        }
    }
    return Status::Ok;
}

i64 dom_depth(const Registry& registry, const string& parent) {
    i64 depth = 0;
    string node = parent;
    while (node != kRoot && !node.empty()) {
        const Folder* entry = reg_lookup(registry, node);
        if (entry == nullptr) {
            break;
        }
        ++depth;
        node = entry->parent;
        if (depth > kMaxDepth) {
            break;
        }
    }
    return depth;
}

}  // namespace engine
