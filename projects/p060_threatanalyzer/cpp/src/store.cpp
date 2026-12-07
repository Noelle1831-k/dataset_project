#include "app.hpp"

Threat make_threat(const std::string &id, int severity, int confidence,
                   const std::string &source, int status) {
    Threat record;
    record.id = id;
    record.severity = severity;
    record.confidence = confidence;
    record.source = source;
    record.status = status;
    return record;
}

Store::Store() {
    items.reserve(64);
}

int Store::count() const {
    return static_cast<int>(items.size());
}

bool Store::full() const {
    return static_cast<int>(items.size()) >= CAPACITY;
}

Threat *Store::find(const std::string &id) {
    for (Threat &record : items) {
        if (record.id == id) {
            return &record;
        }
    }
    return nullptr;
}

int Store::index_of(const std::string &id) const {
    for (std::size_t index = 0; index < items.size(); index += 1) {
        if (items[index].id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool Store::insert(const Threat &record) {
    if (full() || find(record.id) != nullptr) {
        return false;
    }
    items.push_back(record);
    return true;
}

bool Store::remove(const std::string &id, Threat &removed) {
    int index = index_of(id);
    if (index < 0) {
        return false;
    }
    removed = items[static_cast<std::size_t>(index)];
    items.erase(items.begin() + index);
    return true;
}

bool Store::replace(const std::string &id, const Threat &record) {
    int index = index_of(id);
    if (index < 0) {
        return false;
    }
    items[static_cast<std::size_t>(index)] = record;
    return true;
}

std::vector<std::string> Store::all_ids() const {
    std::vector<std::string> ids;
    for (const Threat &record : items) {
        ids.push_back(record.id);
    }
    return ids;
}

void Store::clear() {
    items.clear();
}
