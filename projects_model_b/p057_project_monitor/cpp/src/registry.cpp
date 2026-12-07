#include "common.hpp"
using namespace std;

namespace engine {

void Registry::add(const Project &project) {
    if (projects_.count(project.ident) != 0) {
        fail("EXISTS");
    }
    projects_[project.ident] = project;
}

bool Registry::contains(const string &ident) const {
    return projects_.count(ident) != 0;
}

Project Registry::get(const string &ident) const {
    auto found = projects_.find(ident);
    if (found == projects_.end()) {
        fail("NOT_FOUND");
    }
    return found->second;
}

void Registry::replace(const Project &project) {
    projects_[project.ident] = project;
}

void Registry::restore(const Project &project) {
    projects_[project.ident] = project;
}

Project Registry::remove(const string &ident) {
    Project project = get(ident);
    projects_.erase(ident);
    return project;
}

vector<Project> Registry::allProjects() const {
    vector<Project> result;
    for (const auto &entry : projects_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return projects_.size();
}

}  // namespace engine
