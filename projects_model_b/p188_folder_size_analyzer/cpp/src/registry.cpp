#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Folder* reg_lookup(Registry& registry, const string& fid) {
    auto it = registry.items.find(fid);
    if (it == registry.items.end()) {
        return nullptr;
    }
    return &it->second;
}

const Folder* reg_lookup(const Registry& registry, const string& fid) {
    auto it = registry.items.find(fid);
    if (it == registry.items.end()) {
        return nullptr;
    }
    return &it->second;
}

void reg_add(Registry& registry, const Folder& folder) {
    registry.items[folder.fid] = folder;
}

void reg_remove(Registry& registry, const string& fid) {
    registry.items.erase(fid);
}

void reg_update(Registry& registry, const string& fid, i64 size, i64 files) {
    Folder* folder = reg_lookup(registry, fid);
    if (folder == nullptr) {
        return;
    }
    folder->size = size;
    folder->files = files;
}

size_t reg_count(const Registry& registry) {
    return registry.items.size();
}

vector<Folder> reg_entries(const Registry& registry, const string* parent) {
    vector<Folder> rows;
    for (const auto& entry : registry.items) {
        if (parent == nullptr || entry.second.parent == *parent) {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

void reg_child_stats(const Registry& registry, const string& parent,
                     i64& children, i64& bytes) {
    children = 0;
    bytes = 0;
    for (const auto& entry : registry.items) {
        if (entry.second.parent == parent) {
            ++children;
            bytes += entry.second.size;
        }
    }
}

i64 reg_total_bytes(const Registry& registry) {
    i64 total = 0;
    for (const auto& entry : registry.items) {
        total += entry.second.size;
    }
    return total;
}

i64 reg_total_files(const Registry& registry) {
    i64 total = 0;
    for (const auto& entry : registry.items) {
        total += entry.second.files;
    }
    return total;
}

}  // namespace engine
