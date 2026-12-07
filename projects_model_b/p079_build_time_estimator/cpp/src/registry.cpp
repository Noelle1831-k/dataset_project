#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Project &project) {
    if (items_.count(project.ident) != 0) {
        return false;
    }
    items_[project.ident] = project;
    ++mutation_count_;
    return true;
}

bool Registry::put(const Project &project) {
    auto found = items_.find(project.ident);
    if (found == items_.end()) {
        return false;
    }
    found->second = project;
    ++mutation_count_;
    return true;
}

const Project *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    ++mutation_count_;
    return true;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

int Registry::mutation_count() const {
    return mutation_count_;
}

vector<Project> Registry::all_projects() const {
    vector<Project> projects;
    projects.reserve(items_.size());
    for (const auto &entry : items_) {
        projects.push_back(entry.second);
    }
    return projects;
}

Snapshot Registry::snapshot() const {
    return items_;
}

void Registry::restore(const Snapshot &state) {
    items_ = state;
}

i64 Registry::total_minutes() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += dom_estimate(entry.second).total;
    }
    return total;
}

}  // namespace engine
