#include "common.hpp"
using namespace std;
namespace engine {

Clip* reg_find_clip(Registry& registry, const string& id) {
    auto it = registry.clips.find(id);
    return it == registry.clips.end() ? nullptr : &it->second;
}

Project* reg_find_project(Registry& registry, const string& id) {
    auto it = registry.projects.find(id);
    return it == registry.projects.end() ? nullptr : &it->second;
}

void reg_add_clip(Registry& registry, const Clip& clip) { registry.clips[clip.id] = clip; }

void reg_add_project(Registry& registry, const Project& project) {
    registry.projects[project.id] = project;
}

vector<string> reg_projects_using(const Registry& registry, const string& cid) {
    vector<string> ids;
    for (const auto& entry : registry.projects) {
        const vector<string>& refs = entry.second.clipIds;
        if (find(refs.begin(), refs.end(), cid) != refs.end()) ids.push_back(entry.first);
    }
    return ids;
}

void reg_remove_clip(Registry& registry, const string& cid) { registry.clips.erase(cid); }

int reg_rebuild(Registry& registry, const vector<string>& ids) {
    int rebuilt = 0;
    for (const string& pid : ids) {
        auto it = registry.projects.find(pid);
        if (it == registry.projects.end()) continue;
        Project old = it->second;
        registry.projects[pid] = dom_assemble(
            pid, old.clipIds, old.mode, old.requested, registry.clips);
        ++rebuilt;
    }
    return rebuilt;
}
}
