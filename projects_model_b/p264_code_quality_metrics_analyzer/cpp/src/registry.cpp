#include "common.hpp"

namespace engine {
const Project* Registry::get(const std::string& projectId) const {
    auto found = items_.find(projectId);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::add(const Project& project) {
    return items_.emplace(project.projectId, project).second;
}

bool Registry::replace(const Project& project) {
    auto found = items_.find(project.projectId);
    if (found == items_.end()) return false;
    found->second = project;
    return true;
}

bool Registry::remove(const std::string& projectId) {
    return items_.erase(projectId) > 0U;
}

std::vector<Project> Registry::all() const {
    std::vector<Project> projects;
    projects.reserve(items_.size());
    for (const auto& entry : items_) projects.push_back(entry.second);
    std::sort(projects.begin(), projects.end(), [](const Project& left, const Project& right) {
        return left.projectId < right.projectId;
    });
    return projects;
}

void Registry::replaceAll(const std::vector<Project>& projects) {
    items_.clear();
    for (const Project& project : projects) items_[project.projectId] = project;
}

std::size_t Registry::count() const {
    return items_.size();
}
} // namespace engine
