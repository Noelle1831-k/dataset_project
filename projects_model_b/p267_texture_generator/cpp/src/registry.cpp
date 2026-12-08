#include "common.hpp"

namespace engine {

using namespace std;

i64 Registry::count() const {
    return static_cast<i64>(order.size());
}

bool Registry::has(const string &tid) const {
    return items.find(tid) != items.end();
}

const Texture *Registry::get(const string &tid) const {
    auto entry = items.find(tid);
    if (entry == items.end()) {
        return nullptr;
    }
    return &entry->second;
}

void Registry::add(const Texture &tex) {
    items[tex.tid] = tex;
    order.push_back(tex.tid);
}

bool Registry::replace(const Texture &tex) {
    auto entry = items.find(tex.tid);
    if (entry == items.end()) {
        return false;
    }
    entry->second = tex;
    return true;
}

bool Registry::remove(const string &tid) {
    auto entry = items.find(tid);
    if (entry == items.end()) {
        return false;
    }
    items.erase(entry);
    order.erase(std::remove(order.begin(), order.end(), tid), order.end());
    return true;
}

vector<string> Registry::ids() const {
    return order;
}

vector<Texture> Registry::values() const {
    vector<Texture> out;
    out.reserve(order.size());
    for (const string &tid : order) {
        out.push_back(items.at(tid));
    }
    return out;
}

i64 Registry::total_of(const string &field) const {
    i64 total = 0;
    for (const Texture &tex : values()) {
        total += tex.value_of(field);
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.items = items;
    snap.order = order;
    return snap;
}

i64 Registry::restore(const Snapshot &snap) {
    items = snap.items;
    order = snap.order;
    return count();
}

}  // namespace engine
