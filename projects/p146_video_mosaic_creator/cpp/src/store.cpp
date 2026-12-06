#include "app.hpp"

Project *find_project(Store &store, const std::string &pid) {
    auto found = store.projects.find(pid);
    if (found == store.projects.end()) {
        return nullptr;
    }
    return &found->second;
}

const Project *find_project(const Store &store, const std::string &pid) {
    auto found = store.projects.find(pid);
    if (found == store.projects.end()) {
        return nullptr;
    }
    return &found->second;
}

Clip *find_clip(Store &store, const std::string &cid) {
    auto found = store.clips.find(cid);
    if (found == store.clips.end()) {
        return nullptr;
    }
    return &found->second;
}

const Clip *find_clip(const Store &store, const std::string &cid) {
    auto found = store.clips.find(cid);
    if (found == store.clips.end()) {
        return nullptr;
    }
    return &found->second;
}

std::vector<Clip> project_clips(const Store &store, const std::string &pid) {
    std::vector<Clip> found;
    for (const auto &entry : store.clips) {
        if (entry.second.project_id == pid) {
            found.push_back(entry.second);
        }
    }
    return found;
}

Clip *cell_owner(Store &store, const std::string &pid, int cell) {
    for (auto &entry : store.clips) {
        Clip &clip = entry.second;
        if (clip.project_id == pid && clip.cell == cell) {
            return &clip;
        }
    }
    return nullptr;
}

int cell_count(const Project &project) {
    return project.rows * project.cols;
}

bool has_project_capacity(const Store &store) {
    return static_cast<int>(store.projects.size()) < MAX_PROJECTS;
}

bool has_clip_capacity(const Store &store) {
    return static_cast<int>(store.clips.size()) < MAX_CLIPS;
}
