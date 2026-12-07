#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const MediaFile &record) {
    if (items_.find(record.fid) != items_.end() || nameUsed(record.name)) {
        return false;
    }
    items_[record.fid] = record;
    return true;
}

MediaFile *Registry::get(const string &fid) {
    auto found = items_.find(fid);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &fid, MediaFile &out) {
    auto found = items_.find(fid);
    if (found == items_.end()) {
        return false;
    }
    out = found->second;
    items_.erase(found);
    return true;
}

void Registry::restore(const MediaFile &record) {
    items_[record.fid] = cloneFile(record);
}

void Registry::erase(const string &fid) {
    items_.erase(fid);
}

size_t Registry::count() const {
    return items_.size();
}

bool Registry::nameUsed(const string &name, const string &exclude) const {
    for (const auto &entry : items_) {
        if (entry.second.fid != exclude && entry.second.name == name) {
            return true;
        }
    }
    return false;
}

vector<MediaFile> Registry::records() const {
    vector<MediaFile> listed;
    for (const auto &entry : items_) {
        listed.push_back(entry.second);
    }
    sort(listed.begin(), listed.end(), [](const MediaFile &left, const MediaFile &right) {
        return left.fid < right.fid;
    });
    return listed;
}

vector<MediaFile> Registry::allRecords() const {
    vector<MediaFile> listed;
    for (const auto &entry : items_) {
        listed.push_back(entry.second);
    }
    return listed;
}
