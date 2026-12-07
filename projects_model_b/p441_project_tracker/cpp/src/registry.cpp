#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Project &project) {
    items_[project.pid] = project;
}

Project *Registry::get(const string &pid) {
    auto it = items_.find(pid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Project *Registry::get(const string &pid) const {
    auto it = items_.find(pid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::remove(const string &pid) {
    return items_.erase(pid) > 0;
}

bool Registry::contains(const string &pid) const {
    return items_.count(pid) > 0;
}

size_t Registry::size() const {
    return items_.size();
}

vector<Project> Registry::all_projects() const {
    vector<Project> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(),
         [](const Project &left, const Project &right) { return left.pid < right.pid; });
    return result;
}

vector<Project> Registry::clone_state() const {
    return all_projects();
}

void Registry::restore(const vector<Project> &state) {
    items_.clear();
    for (const Project &project : state) {
        items_[project.pid] = project;
    }
}

map<string, i64> Registry::status_counts() const {
    map<string, i64> counts;
    counts[STATUS_OPEN] = 0;
    counts[STATUS_HOLD] = 0;
    counts[STATUS_DONE] = 0;
    for (const auto &entry : items_) {
        auto found = counts.find(entry.second.status);
        if (found != counts.end()) {
            found->second += 1;
        }
    }
    return counts;
}
