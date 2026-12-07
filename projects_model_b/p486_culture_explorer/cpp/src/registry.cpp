#include "common.hpp"
using namespace std;
namespace engine {
bool Registry::add(const Item& item) {
    if (items.count(item.id) != 0) {
        return false;
    }
    items.emplace(item.id, item);
    return true;
}

Item* Registry::get(const string& id) {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

const Item* Registry::get(const string& id) const {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::remove(const string& id) {
    return items.erase(id) > 0;
}

vector<Item> Registry::all() const {
    vector<Item> result;
    for (const auto& entry : items) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Item& left, const Item& right) {
        return left.id < right.id;
    });
    return result;
}

size_t Registry::size() const {
    return items.size();
}

size_t Registry::culture_count() const {
    set<string> cultures;
    for (const auto& entry : items) {
        cultures.insert(entry.second.culture);
    }
    return cultures.size();
}

map<string, Item> Registry::snapshot() const {
    map<string, Item> image;
    for (const auto& entry : items) {
        image.emplace(entry.first, entry.second);
    }
    return image;
}

void Registry::restore(const map<string, Item>& image) {
    items.clear();
    for (const auto& entry : image) {
        items.emplace(entry.first, entry.second);
    }
}
}
