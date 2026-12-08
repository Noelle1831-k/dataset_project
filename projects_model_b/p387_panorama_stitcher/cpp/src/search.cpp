#include "common.hpp"

namespace engine {

bool isField(const std::string& name) {
    return name == "exposure" || name == "width" || name == "height" ||
           name == "rotation" || name == "overlap" || name == "tint";
}

i64 fieldValue(const Frame& frame, const std::string& name) {
    if (name == "width") {
        return frame.width;
    }
    if (name == "height") {
        return frame.height;
    }
    if (name == "rotation") {
        return frame.rotation;
    }
    if (name == "overlap") {
        return frame.overlap;
    }
    if (name == "tint") {
        return frame.tint;
    }
    return frame.exposure;
}

std::vector<Frame> filterFrames(const Registry& registry, const std::string& field, i64 low,
                                i64 high, const std::string& sortField, bool descending, i64 limit) {
    std::vector<Frame> picked;
    for (const Frame& frame : registry.frames()) {
        i64 value = fieldValue(frame, field);
        if (value >= low && value <= high) {
            picked.push_back(frame);
        }
    }
    std::sort(picked.begin(), picked.end(), [&](const Frame& left, const Frame& right) {
        i64 a = fieldValue(left, sortField);
        i64 b = fieldValue(right, sortField);
        if (a != b) {
            return descending ? a > b : a < b;
        }
        return left.id < right.id;
    });
    if (limit > 0 && static_cast<i64>(picked.size()) > limit) {
        picked.resize(static_cast<std::size_t>(limit));
    }
    return picked;
}

std::vector<Project> ranking(const std::vector<Project>& projects) {
    std::vector<Project> ordered = projects;
    std::sort(ordered.begin(), ordered.end(), [](const Project& left, const Project& right) {
        if (left.quality != right.quality) {
            return left.quality > right.quality;
        }
        if (left.pixels != right.pixels) {
            return left.pixels > right.pixels;
        }
        return left.id < right.id;
    });
    return ordered;
}

int rankOf(const std::vector<Project>& projects, const std::string& id) {
    std::vector<Project> ordered = ranking(projects);
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (ordered[i].id == id) {
            return static_cast<int>(i) + 1;
        }
    }
    return 0;
}

const Project* bestProject(const std::vector<Project>& projects) {
    if (projects.empty()) {
        return nullptr;
    }
    const Project* best = &projects[0];
    for (const Project& project : projects) {
        if (project.quality > best->quality ||
            (project.quality == best->quality && project.pixels > best->pixels) ||
            (project.quality == best->quality && project.pixels == best->pixels && project.id < best->id)) {
            best = &project;
        }
    }
    return best;
}

} // namespace engine
