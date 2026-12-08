#include "common.hpp"

namespace engine {

int Registry::frameCount() const {
    return static_cast<int>(frames_.size());
}

int Registry::projectCount() const {
    return static_cast<int>(projects_.size());
}

Frame* Registry::findFrame(const std::string& id) {
    for (Frame& frame : frames_) {
        if (frame.id == id) {
            return &frame;
        }
    }
    return nullptr;
}

const Frame* Registry::findFrame(const std::string& id) const {
    for (const Frame& frame : frames_) {
        if (frame.id == id) {
            return &frame;
        }
    }
    return nullptr;
}

Project* Registry::findProject(const std::string& id) {
    for (Project& project : projects_) {
        if (project.id == id) {
            return &project;
        }
    }
    return nullptr;
}

const Project* Registry::findProject(const std::string& id) const {
    for (const Project& project : projects_) {
        if (project.id == id) {
            return &project;
        }
    }
    return nullptr;
}

Status Registry::addFrame(const Frame& frame) {
    if (findFrame(frame.id) != nullptr) {
        return Status::Exists;
    }
    if (frameCount() >= kMaxFrames) {
        return Status::Limit;
    }
    frames_.push_back(frame);
    return Status::Ok;
}

Status Registry::removeFrame(const std::string& id) {
    for (std::size_t i = 0; i < frames_.size(); ++i) {
        if (frames_[i].id == id) {
            frames_.erase(frames_.begin() + static_cast<std::ptrdiff_t>(i));
            return Status::Ok;
        }
    }
    return Status::NotFound;
}

Status Registry::addProject(const Project& project) {
    if (findProject(project.id) != nullptr) {
        return Status::Exists;
    }
    if (projectCount() >= kMaxProjects) {
        return Status::Limit;
    }
    projects_.push_back(project);
    return Status::Ok;
}

const std::vector<Frame>& Registry::frames() const {
    return frames_;
}

const std::vector<Project>& Registry::projects() const {
    return projects_;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.frames = frames_;
    state.projects = projects_;
    return state;
}

void Registry::restore(const Snapshot& snapshot) {
    frames_ = snapshot.frames;
    projects_ = snapshot.projects;
}

} // namespace engine
