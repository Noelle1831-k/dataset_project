#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Registry::link(const Item& item) {
    regions[item.region].insert(item.ident);
    media[item.medium].insert(item.ident);
}

void engine::Registry::unlink(const Item& item) {
    auto region = regions.find(item.region);
    if (region != regions.end()) {
        region->second.erase(item.ident);
        if (region->second.empty()) {
            regions.erase(region);
        }
    }
    auto medium = media.find(item.medium);
    if (medium != media.end()) {
        medium->second.erase(item.ident);
        if (medium->second.empty()) {
            media.erase(medium);
        }
    }
}

bool engine::Registry::add(const Item& item) {
    if (items.count(item.ident) != 0) {
        return false;
    }
    items[item.ident] = item;
    link(item);
    return true;
}

const engine::Item* engine::Registry::get(const string& ident) const {
    auto found = items.find(ident);
    return found == items.end() ? nullptr : &found->second;
}

bool engine::Registry::replace(const Item& item) {
    auto found = items.find(item.ident);
    if (found == items.end()) {
        return false;
    }
    unlink(found->second);
    found->second = item;
    link(item);
    return true;
}

bool engine::Registry::remove(const string& ident) {
    auto found = items.find(ident);
    if (found == items.end()) {
        return false;
    }
    unlink(found->second);
    items.erase(found);
    return true;
}

vector<engine::Item> engine::Registry::all_items() const {
    vector<Item> result;
    for (const auto& entry : items) {
        result.push_back(entry.second);
    }
    return result;
}

vector<engine::Item> engine::Registry::candidates(const string* region, const string* medium) const {
    set<string> selected;
    bool narrowed = false;
    if (region != nullptr) {
        narrowed = true;
        auto bucket = regions.find(*region);
        if (bucket != regions.end()) {
            selected = bucket->second;
        }
    }
    if (medium != nullptr) {
        auto bucket = media.find(*medium);
        set<string> medium_ids;
        if (bucket != media.end()) {
            medium_ids = bucket->second;
        }
        if (!narrowed) {
            selected = medium_ids;
            narrowed = true;
        } else {
            set<string> intersection;
            for (const string& ident : selected) {
                if (medium_ids.count(ident) != 0) {
                    intersection.insert(ident);
                }
            }
            selected = intersection;
        }
    }
    if (!narrowed) {
        return all_items();
    }
    vector<Item> result;
    for (const string& ident : selected) {
        auto found = items.find(ident);
        if (found != items.end()) {
            result.push_back(found->second);
        }
    }
    return result;
}

std::map<string, engine::Item> engine::Registry::snapshot() const {
    return items;
}

void engine::Registry::restore(const std::map<string, Item>& source) {
    items = source;
    regions.clear();
    media.clear();
    for (const auto& entry : items) {
        link(entry.second);
    }
}

size_t engine::Registry::count() const {
    return items.size();
}

size_t engine::reg_count(const Registry& registry) {
    return registry.count();
}

const engine::Item* engine::reg_find(const Registry& registry, const string& ident) {
    return registry.get(ident);
}

bool engine::reg_add(Registry& registry, const Item& item) {
    return registry.add(item);
}

bool engine::reg_replace(Registry& registry, const Item& item) {
    return registry.replace(item);
}

bool engine::reg_remove(Registry& registry, const string& ident) {
    return registry.remove(ident);
}

void engine::reg_restore(Registry& registry, const std::map<string, Item>& source) {
    registry.restore(source);
}
