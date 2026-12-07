#include "app.hpp"

Store::Store(int cap) : capacity(cap) {}

int Store::size() const {
    return static_cast<int>(items.size());
}

bool Store::has(const std::string &id) const {
    return items.find(id) != items.end();
}

const Track *Store::get(const std::string &id) const {
    std::map<std::string, Track>::const_iterator it = items.find(id);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

Track *Store::find(const std::string &id) {
    std::map<std::string, Track>::iterator it = items.find(id);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::put(const Track &track) {
    if (static_cast<int>(items.size()) >= capacity && !has(track.id)) {
        return false;
    }
    items[track.id] = track;
    return true;
}

bool Store::remove(const std::string &id, Track &out) {
    std::map<std::string, Track>::iterator it = items.find(id);
    if (it == items.end()) {
        return false;
    }
    out = it->second;
    items.erase(it);
    return true;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> result;
    std::map<std::string, Track>::const_iterator it = items.begin();
    while (it != items.end()) {
        result.push_back(it->first);
        ++it;
    }
    return result;
}

History::History(int cap) : limit(cap) {}

int History::size() const {
    return static_cast<int>(records.size());
}

void History::record_add(const Track &track) {
    HistoryRecord record;
    record.kind = "add";
    record.track = track;
    record.field = "";
    record.old_value = 0;
    if (static_cast<int>(records.size()) >= limit) {
        records.erase(records.begin());
    }
    records.push_back(record);
}

void History::record_remove(const Track &track) {
    HistoryRecord record;
    record.kind = "remove";
    record.track = track;
    record.field = "";
    record.old_value = 0;
    if (static_cast<int>(records.size()) >= limit) {
        records.erase(records.begin());
    }
    records.push_back(record);
}

void History::record_set(const Track &track, const std::string &field, int old_value) {
    HistoryRecord record;
    record.kind = "set";
    record.track = track;
    record.field = field;
    record.old_value = old_value;
    if (static_cast<int>(records.size()) >= limit) {
        records.erase(records.begin());
    }
    records.push_back(record);
}

bool History::pop(HistoryRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}
