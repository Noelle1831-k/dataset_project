#include "common.hpp"

namespace engine {

namespace {

struct FrameStats {
    i64 minimum = 0;
    i64 maximum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 meanTint = 0;
    i64 minOverlap = 0;
};

FrameStats computeStats(const std::vector<Frame>& frames) {
    FrameStats stats;
    if (frames.empty()) {
        return stats;
    }
    std::vector<i64> exposures;
    i64 totalExposure = 0;
    i64 totalTint = 0;
    stats.minimum = frames[0].exposure;
    stats.maximum = frames[0].exposure;
    stats.minOverlap = frames[0].overlap;
    for (const Frame& frame : frames) {
        exposures.push_back(frame.exposure);
        totalExposure += frame.exposure;
        totalTint += frame.tint;
        if (frame.exposure < stats.minimum) {
            stats.minimum = frame.exposure;
        }
        if (frame.exposure > stats.maximum) {
            stats.maximum = frame.exposure;
        }
        if (frame.overlap < stats.minOverlap) {
            stats.minOverlap = frame.overlap;
        }
    }
    std::sort(exposures.begin(), exposures.end());
    const i64 count = static_cast<i64>(exposures.size());
    stats.mean = floorDiv(totalExposure, count);
    stats.meanTint = floorDiv(totalTint, count);
    std::size_t middle = exposures.size() / 2;
    if (exposures.size() % 2 == 1) {
        stats.median = exposures[middle];
    } else {
        stats.median = floorDiv(exposures[middle - 1] + exposures[middle], 2);
    }
    return stats;
}

Status reportFrames(const Registry& registry, std::string& line) {
    FrameStats stats = computeStats(registry.frames());
    line = "OK REPORT scope=frames count=" + std::to_string(registry.frameCount()) +
           " min_exposure=" + std::to_string(stats.minimum) +
           " max_exposure=" + std::to_string(stats.maximum) +
           " mean_exposure=" + std::to_string(stats.mean) +
           " median_exposure=" + std::to_string(stats.median) +
           " mean_tint=" + std::to_string(stats.meanTint) +
           " min_overlap=" + std::to_string(stats.minOverlap);
    return Status::Ok;
}

Status reportProjects(const Registry& registry, std::string& line) {
    const std::vector<Project>& projects = registry.projects();
    i64 totalPixels = 0;
    i64 totalQuality = 0;
    for (const Project& project : projects) {
        totalPixels += project.pixels;
        totalQuality += project.quality;
    }
    const i64 count = static_cast<i64>(projects.size());
    const Project* best = bestProject(projects);
    std::string bestId = best == nullptr ? "-" : best->id;
    i64 bestQuality = best == nullptr ? 0 : best->quality;
    i64 meanQuality = count == 0 ? 0 : totalQuality / count;
    line = "OK REPORT scope=projects count=" + std::to_string(count) +
           " best=" + bestId + " best_quality=" + std::to_string(bestQuality) +
           " mean_quality=" + std::to_string(meanQuality) +
           " total_pixels=" + std::to_string(totalPixels);
    return Status::Ok;
}

Status reportProject(const Registry& registry, const std::string& id, std::string& line) {
    const Project* project = registry.findProject(id);
    if (project == nullptr) {
        return Status::NotFound;
    }
    int rank = rankOf(registry.projects(), id);
    line = "OK REPORT project=" + project->id + " band=" + project->band +
           " frames=" + std::to_string(project->frameIds.size()) +
           " width=" + std::to_string(project->width) +
           " height=" + std::to_string(project->height) +
           " pixels=" + std::to_string(project->pixels) +
           " quality=" + std::to_string(project->quality) +
           " grade=" + project->grade + " rank=" + std::to_string(rank);
    return Status::Ok;
}

} // namespace

Status report(const Args& args, const Registry& registry, std::string& line) {
    for (const Arg& arg : args) {
        if (arg.key != "scope" && arg.key != "project") {
            return Status::BadArg;
        }
    }
    const Arg* projectArg = findArg(args, "project");
    if (projectArg != nullptr) {
        if (findArg(args, "scope") != nullptr) {
            return Status::BadArg;
        }
        if (!validTag(projectArg->value)) {
            return Status::BadArg;
        }
        return reportProject(registry, projectArg->value, line);
    }
    std::string scope = "frames";
    const Arg* scopeArg = findArg(args, "scope");
    if (scopeArg != nullptr) {
        scope = toLower(scopeArg->value);
    }
    if (scope == "frames") {
        return reportFrames(registry, line);
    }
    if (scope == "projects") {
        return reportProjects(registry, line);
    }
    return Status::BadArg;
}

} // namespace engine
