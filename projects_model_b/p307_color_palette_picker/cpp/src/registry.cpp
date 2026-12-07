#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

bool Registry::create(const string &project_id) {
    if (has(project_id)) {
        return false;
    }
    projects_[project_id] = vector<Color>();
    return true;
}

bool Registry::has(const string &project_id) const {
    return projects_.find(project_id) != projects_.end();
}

vector<Color> *Registry::colors(const string &project_id) {
    auto found = projects_.find(project_id);
    return found == projects_.end() ? nullptr : &found->second;
}

const vector<Color> *Registry::colors(const string &project_id) const {
    auto found = projects_.find(project_id);
    return found == projects_.end() ? nullptr : &found->second;
}

Color *Registry::find(const string &project_id, const string &hex) {
    vector<Color> *bucket = colors(project_id);
    if (bucket == nullptr) {
        return nullptr;
    }
    for (Color &color : *bucket) {
        if (color.hex == hex) {
            return &color;
        }
    }
    return nullptr;
}

bool Registry::add(const string &project_id, const Color &color) {
    vector<Color> *bucket = colors(project_id);
    if (bucket == nullptr || bucket->size() >= static_cast<size_t>(MAX_COLORS)) {
        return false;
    }
    bucket->push_back(color);
    add_calls_ += 1;
    return true;
}

bool Registry::update(const string &project_id, const string &hex, i64 weight) {
    Color *color = find(project_id, hex);
    if (color == nullptr) {
        return false;
    }
    color->weight = weight;
    return true;
}

bool Registry::remove(const string &project_id, const string &hex) {
    vector<Color> *bucket = colors(project_id);
    if (bucket == nullptr) {
        return false;
    }
    for (auto it = bucket->begin(); it != bucket->end(); ++it) {
        if (it->hex == hex) {
            bucket->erase(it);
            remove_calls_ += 1;
            return true;
        }
    }
    return false;
}

vector<pair<string, i64>> Registry::snapshot(const string &project_id) const {
    vector<pair<string, i64>> pairs;
    const vector<Color> *bucket = colors(project_id);
    if (bucket == nullptr) {
        return pairs;
    }
    for (const Color &color : *bucket) {
        pairs.emplace_back(color.hex, color.weight);
    }
    return pairs;
}

int Registry::restore(const string &project_id,
                      const vector<pair<string, i64>> &pairs) {
    vector<Color> rebuilt;
    rebuilt.reserve(pairs.size());
    for (const auto &entry : pairs) {
        rebuilt.push_back(dom_build_color(entry.first, entry.second));
    }
    int count = static_cast<int>(rebuilt.size());
    projects_[project_id] = rebuilt;
    return count;
}

size_t Registry::project_count() const {
    return projects_.size();
}

bool Registry::at_capacity() const {
    return projects_.size() >= static_cast<size_t>(MAX_PROJECTS);
}

size_t Registry::total_swatches() const {
    size_t total = 0;
    for (const auto &entry : projects_) {
        total += entry.second.size();
    }
    return total;
}
