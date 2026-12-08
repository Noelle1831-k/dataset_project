#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::has(const string &ident) const {
    return items_.find(ident) != items_.end();
}

Color Repository::get(const string &ident) const {
    return items_.at(ident);
}

bool Repository::add(const Color &color) {
    if (items_.find(color.ident) != items_.end()) {
        return false;
    }
    items_[color.ident] = color;
    return true;
}

bool Repository::replace(const Color &color) {
    if (items_.find(color.ident) == items_.end()) {
        return false;
    }
    items_[color.ident] = color;
    return true;
}

bool Repository::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

size_t Repository::count() const {
    return items_.size();
}

vector<string> Repository::ids() const {
    vector<string> keys;
    for (const auto &entry : items_) {
        keys.push_back(entry.first);
    }
    return keys;
}

vector<Color> Repository::values() const {
    vector<Color> colors;
    for (const auto &entry : items_) {
        colors.push_back(entry.second);
    }
    std::sort(colors.begin(), colors.end(), [](const Color &a, const Color &b) {
        return a.ident < b.ident;
    });
    return colors;
}

map<string, int> Repository::role_counts() const {
    map<string, int> totals;
    for (const string &role : palette_roles()) {
        totals[role] = 0;
    }
    for (const auto &entry : items_) {
        totals[entry.second.role] += 1;
    }
    return totals;
}

vector<Color> Repository::snapshot() const {
    return values();
}

void Repository::restore(const vector<Color> &snapshot) {
    items_.clear();
    for (const Color &color : snapshot) {
        items_[color.ident] = color;
    }
}
