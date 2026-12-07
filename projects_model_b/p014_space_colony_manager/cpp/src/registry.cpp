#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() {
    reset();
}

void Registry::reset() {
    items_.clear();
    next_id_ = 1;
}

Structure& Registry::add(const string& kind, int level) {
    Structure item;
    item.id = next_id_;
    item.kind = kind;
    item.level = level;
    ++next_id_;
    items_.push_back(item);
    return items_.back();
}

Structure* Registry::get(const string& label) {
    return const_cast<Structure*>(
        static_cast<const Registry*>(this)->get(label));
}

const Structure* Registry::get(const string& label) const {
    if (label.size() < 2 || toupper(static_cast<unsigned char>(label[0])) != 'S') {
        return nullptr;
    }
    const string digits = label.substr(1);
    for (char ch : digits) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return nullptr;
        }
    }
    long long target = 0;
    try {
        target = stoll(digits);
    } catch (const exception&) {
        return nullptr;
    }
    for (const Structure& item : items_) {
        if (item.id == static_cast<int>(target)) {
            return &item;
        }
    }
    return nullptr;
}

int Registry::count_kind(const string& kind) const {
    int total = 0;
    for (const Structure& item : items_) {
        if (item.kind == kind) {
            ++total;
        }
    }
    return total;
}

i64 Registry::capacity() const {
    i64 total = BASE_CAPACITY;
    for (const Structure& item : items_) {
        if (item.kind == "hab") {
            total += 8LL * item.level;
        }
    }
    return total;
}

const vector<Structure>& Registry::items() const {
    return items_;
}

vector<Structure> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const vector<Structure>& rows) {
    items_ = rows;
    next_id_ = 1;
    for (const Structure& item : items_) {
        if (item.id >= next_id_) {
            next_id_ = item.id + 1;
        }
    }
}
