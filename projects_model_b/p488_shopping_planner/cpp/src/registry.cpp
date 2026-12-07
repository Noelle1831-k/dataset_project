#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &id) const {
    return rows.find(id) != rows.end();
}

void Registry::add(const Item &item) {
    if (has(item.id)) {
        throw ProtocolError(Status::Dup);
    }
    rows[item.id] = item;
}

Item Registry::get(const string &id) const {
    auto found = rows.find(id);
    if (found == rows.end()) {
        throw ProtocolError(Status::NotFound);
    }
    return found->second;
}

void Registry::put(const Item &item) {
    if (!has(item.id)) {
        throw ProtocolError(Status::NotFound);
    }
    rows[item.id] = item;
}

void Registry::remove(const string &id) {
    if (!has(id)) {
        throw ProtocolError(Status::NotFound);
    }
    rows.erase(id);
}

size_t Registry::size() const {
    return rows.size();
}

unordered_map<string, Item> Registry::snapshot() const {
    return rows;
}

void Registry::restore(const unordered_map<string, Item> &state) {
    rows = state;
}

vector<Item> Registry::list() const {
    vector<Item> result;
    result.reserve(rows.size());
    for (const auto &entry : rows) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Item &left, const Item &right) {
        return left.id < right.id;
    });
    return result;
}

Counters Registry::counters() const {
    Counters total;
    for (const auto &entry : rows) {
        total.qty += entry.second.qty;
        total.spend += entry.second.spend();
        total.value += entry.second.value();
    }
    return total;
}
