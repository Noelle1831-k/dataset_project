#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Element& element) {
    auto inserted = items.emplace(element.id, element);
    if (!inserted.second) return false;
    total_weight += element.weight;
    return true;
}

Element* Registry::find(const string& id) {
    auto found = items.find(id);
    if (found == items.end()) return nullptr;
    return &found->second;
}

bool Registry::replace(const Element& element) {
    auto found = items.find(element.id);
    if (found == items.end()) return false;
    total_weight += element.weight - found->second.weight;
    found->second = element;
    return true;
}

bool Registry::erase(const string& id) {
    auto found = items.find(id);
    if (found == items.end()) return false;
    total_weight -= found->second.weight;
    items.erase(found);
    return true;
}

vector<Element> Registry::all() const {
    vector<string> ids;
    ids.reserve(items.size());
    for (const auto& entry : items) ids.push_back(entry.first);
    sort(ids.begin(), ids.end());
    vector<Element> result;
    for (const string& id : ids) result.push_back(items.at(id));
    return result;
}

map<string, Element> Registry::snapshot() const {
    map<string, Element> state;
    for (const auto& entry : items) state[entry.first] = entry.second;
    return state;
}

void Registry::restore(const map<string, Element>& state) {
    items.clear();
    total_weight = 0;
    for (const auto& entry : state) {
        items[entry.first] = entry.second;
        total_weight += entry.second.weight;
    }
}

size_t Registry::count() const {
    return items.size();
}

i64 Registry::total() const {
    return total_weight;
}
