#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(const vector<Building>& list) {
    items.clear();
    cells.clear();
    for (const Building& item : list) {
        add(item);
    }
}

void Registry::add(const Building& item) {
    items[item.id] = item;
    cells[{item.x, item.y}] = item.id;
}

bool Registry::remove(const string& id) {
    auto found = items.find(id);
    if (found == items.end()) {
        return false;
    }
    cells.erase({found->second.x, found->second.y});
    items.erase(found);
    return true;
}

const Building* Registry::find(const string& id) const {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

Building* Registry::find(const string& id) {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::occupied(i64 x, i64 y) const {
    return cells.find({x, y}) != cells.end();
}

size_t Registry::count() const {
    return items.size();
}

vector<Building> Registry::all() const {
    vector<Building> rows;
    for (const auto& entry : items) {
        rows.push_back(entry.second);
    }
    return rows;
}

