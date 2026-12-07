#include "common.hpp"

namespace engine {

void Journal::record_register(const string &id) {
    Entry entry;
    entry.kind = 0;
    entry.asset_id = id;
    entries.push_back(entry);
}

void Journal::record_finding(const string &id, const string &cve) {
    Entry entry;
    entry.kind = 1;
    entry.asset_id = id;
    entry.cve = cve;
    entries.push_back(entry);
}

void Journal::record_patch(const string &id, const string &cve) {
    Entry entry;
    entry.kind = 2;
    entry.asset_id = id;
    entry.cve = cve;
    entries.push_back(entry);
}

std::size_t Journal::size() const {
    return entries.size();
}

bool Journal::undo_last() {
    if (entries.empty() || registry == nullptr) {
        return false;
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.kind == 0) {
        registry->remove(entry.asset_id);
        return true;
    }
    if (entry.kind == 1) {
        Asset *asset = registry->find(entry.asset_id);
        if (asset == nullptr) {
            return false;
        }
        asset->findings.erase(entry.cve);
        return true;
    }
    Asset *asset = registry->find(entry.asset_id);
    if (asset == nullptr) {
        return false;
    }
    auto it = asset->findings.find(entry.cve);
    if (it == asset->findings.end()) {
        return false;
    }
    it->second.open = true;
    return true;
}

std::size_t Journal::rollback(std::size_t count) {
    std::size_t done = 0;
    while (done < count) {
        if (!undo_last()) {
            break;
        }
        ++done;
    }
    return done;
}

}  // namespace engine
