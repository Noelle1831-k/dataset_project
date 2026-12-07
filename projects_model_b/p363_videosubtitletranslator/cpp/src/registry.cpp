#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Project& project) {
    if (items_.count(project.pid) > 0) return false;
    items_[project.pid] = project;
    ++added_;
    return true;
}

Project* Registry::get(const string& pid) {
    auto it = items_.find(pid);
    if (it == items_.end()) return nullptr;
    return &it->second;
}

bool Registry::remove(const string& pid) {
    auto it = items_.find(pid);
    if (it == items_.end()) return false;
    items_.erase(it);
    ++removed_;
    return true;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

vector<Project*> Registry::all_sorted() {
    vector<Project*> rows;
    for (auto& pair : items_) rows.push_back(&pair.second);
    return rows;
}

Totals Registry::totals() const {
    Totals sum;
    for (const auto& pair : items_) {
        sum.count += 1;
        sum.cues += pair.second.cues;
        sum.chars += pair.second.chars;
        sum.cost += pair.second.cost;
    }
    return sum;
}
