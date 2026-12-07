#include "app.hpp"

namespace vst {

Store::Store() {
    projects.reserve(MAX_PROJECTS);
}

Project* Store::find(const std::string& pid) {
    for (Project& project : projects) {
        if (project.pid == pid) {
            return &project;
        }
    }
    return nullptr;
}

Project* Store::create(const std::string& pid, const std::string& src,
                       const std::string& dst, long long duration,
                       std::string& error) {
    if (projects.size() >= static_cast<std::size_t>(MAX_PROJECTS)) {
        error = "CAPACITY";
        return nullptr;
    }
    if (find(pid) != nullptr) {
        error = "EXISTS";
        return nullptr;
    }
    projects.emplace_back();
    Project& project = projects.back();
    project.pid = pid;
    project.src = src;
    project.dst = dst;
    project.duration = duration;
    project.next_idx = 1;
    return &project;
}

Cue* Project::find_cue(int idx) {
    for (Cue& cue : cues) {
        if (cue.idx == idx) {
            return &cue;
        }
    }
    return nullptr;
}

Cue& Project::add_cue(long long start, long long end,
                      const std::string& text) {
    Cue cue;
    cue.idx = next_idx;
    next_idx += 1;
    cue.start = start;
    cue.end = end;
    cue.text = text;
    cues.push_back(cue);
    return cues.back();
}

void Project::remove_cue(Cue* cue) {
    if (cue == nullptr) {
        return;
    }
    for (std::size_t i = 0; i < cues.size(); ++i) {
        if (&cues[i] == cue) {
            cues.erase(cues.begin() + static_cast<std::ptrdiff_t>(i));
            return;
        }
    }
}

Snapshot Project::export_state() const {
    Snapshot state;
    state.next_idx = next_idx;
    state.cues = cues;
    return state;
}

void Project::restore_state(const Snapshot& state) {
    next_idx = state.next_idx;
    cues = state.cues;
}

}  // namespace vst
