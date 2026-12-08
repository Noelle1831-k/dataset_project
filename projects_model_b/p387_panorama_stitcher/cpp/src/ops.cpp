#include "common.hpp"

namespace engine {

namespace {

struct FieldSpec {
    const char* name;
    i64 low;
    i64 high;
    i64 fallback;
    bool required;
};

const FieldSpec kFrameFields[6] = {
    {"width", kWidthMin, kWidthMax, 0, true},
    {"height", kWidthMin, kWidthMax, 0, true},
    {"exposure", kExposureMin, kExposureMax, 5000, false},
    {"rotation", kRotationMin, kRotationMax, 0, false},
    {"overlap", kOverlapMin, kOverlapMax, 20, false},
    {"tint", kTintMin, kTintMax, 0, false},
};

bool hasUnknownKey(const Args& args, const std::vector<std::string>& allowed) {
    for (const Arg& arg : args) {
        bool found = false;
        for (const std::string& key : allowed) {
            if (arg.key == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return true;
        }
    }
    return false;
}

Status doRegister(const Args& args, Registry& registry, std::string& line) {
    std::vector<std::string> allowed = {"id", "width", "height", "exposure", "rotation", "overlap", "tint"};
    if (hasUnknownKey(args, allowed)) {
        return Status::BadArg;
    }
    const Arg* idArg = findArg(args, "id");
    if (idArg == nullptr || !validTag(idArg->value)) {
        return Status::BadArg;
    }
    Frame frame;
    frame.id = idArg->value;
    for (const FieldSpec& spec : kFrameFields) {
        i64 value = spec.fallback;
        Status status = readInt(args, spec.name, spec.required, spec.fallback, value);
        if (status != Status::Ok) {
            return status;
        }
        if (!inRange(value, spec.low, spec.high)) {
            return Status::Range;
        }
        if (std::string(spec.name) == "width") {
            frame.width = value;
        } else if (std::string(spec.name) == "height") {
            frame.height = value;
        } else if (std::string(spec.name) == "exposure") {
            frame.exposure = value;
        } else if (std::string(spec.name) == "rotation") {
            frame.rotation = value;
        } else if (std::string(spec.name) == "overlap") {
            frame.overlap = value;
        } else {
            frame.tint = value;
        }
    }
    Status status = registry.addFrame(frame);
    if (status != Status::Ok) {
        return status;
    }
    line = "OK REGISTER id=" + frame.id + " frames=" + std::to_string(registry.frameCount());
    return Status::Ok;
}

Status doUpdate(const Args& args, Registry& registry, std::string& line) {
    std::vector<std::string> allowed = {"id", "exposure", "rotation", "tint"};
    if (hasUnknownKey(args, allowed)) {
        return Status::BadArg;
    }
    const Arg* idArg = findArg(args, "id");
    if (idArg == nullptr || !validTag(idArg->value)) {
        return Status::BadArg;
    }
    Frame* frame = registry.findFrame(idArg->value);
    if (frame == nullptr) {
        return Status::NotFound;
    }
    int changed = 0;
    struct Edit {
        const char* name;
        i64 low;
        i64 high;
    };
    const Edit edits[3] = {{"exposure", kExposureMin, kExposureMax},
                           {"rotation", kRotationMin, kRotationMax},
                           {"tint", kTintMin, kTintMax}};
    for (const Edit& edit : edits) {
        if (findArg(args, edit.name) == nullptr) {
            continue;
        }
        i64 value = 0;
        Status status = readInt(args, edit.name, false, 0, value);
        if (status != Status::Ok) {
            return status;
        }
        if (!inRange(value, edit.low, edit.high)) {
            return Status::Range;
        }
        if (std::string(edit.name) == "exposure") {
            frame->exposure = value;
        } else if (std::string(edit.name) == "rotation") {
            frame->rotation = value;
        } else {
            frame->tint = value;
        }
        ++changed;
    }
    if (changed == 0) {
        return Status::BadArg;
    }
    line = "OK UPDATE id=" + frame->id + " exposure=" + std::to_string(frame->exposure) +
           " rotation=" + std::to_string(frame->rotation) + " tint=" + std::to_string(frame->tint);
    return Status::Ok;
}

Status doRemove(const Args& args, Registry& registry, std::string& line) {
    std::vector<std::string> allowed = {"id"};
    if (hasUnknownKey(args, allowed)) {
        return Status::BadArg;
    }
    const Arg* idArg = findArg(args, "id");
    if (idArg == nullptr || !validTag(idArg->value)) {
        return Status::BadArg;
    }
    Status status = registry.removeFrame(idArg->value);
    if (status != Status::Ok) {
        return status;
    }
    line = "OK REMOVE id=" + idArg->value + " remaining=" + std::to_string(registry.frameCount());
    return Status::Ok;
}

Status doStitch(const Args& args, Registry& registry, std::string& line) {
    std::vector<std::string> allowed = {"project", "frames", "mode"};
    if (hasUnknownKey(args, allowed)) {
        return Status::BadArg;
    }
    const Arg* projectArg = findArg(args, "project");
    if (projectArg == nullptr || !validTag(projectArg->value)) {
        return Status::BadArg;
    }
    const Arg* framesArg = findArg(args, "frames");
    std::vector<std::string> ids = framesArg == nullptr ? std::vector<std::string>()
                                                        : splitList(framesArg->value);
    if (ids.size() < 2 || ids.size() > static_cast<std::size_t>(kMaxPlanFrames)) {
        return Status::BadArg;
    }
    for (std::size_t i = 0; i < ids.size(); ++i) {
        for (std::size_t j = i + 1; j < ids.size(); ++j) {
            if (ids[i] == ids[j]) {
                return Status::Duplicate;
            }
        }
    }
    std::string mode = "linear";
    const Arg* modeArg = findArg(args, "mode");
    if (modeArg != nullptr) {
        mode = toLower(modeArg->value);
    }
    if (!validMode(mode)) {
        return Status::BadArg;
    }
    std::vector<const Frame*> picked;
    for (const std::string& id : ids) {
        if (!validTag(id)) {
            return Status::BadArg;
        }
        const Frame* frame = registry.findFrame(id);
        if (frame == nullptr) {
            return Status::NotFound;
        }
        picked.push_back(frame);
    }
    i64 width = picked[0]->width;
    i64 minimumOverlap = 100;
    for (std::size_t i = 1; i < picked.size(); ++i) {
        i64 span = (picked[i]->width * (100 - picked[i]->overlap)) / 100;
        if (span < 1) {
            span = 1;
        }
        width += span;
        if (picked[i]->overlap < minimumOverlap) {
            minimumOverlap = picked[i]->overlap;
        }
    }
    i64 tallest = 0;
    i64 totalExposure = 0;
    for (const Frame* frame : picked) {
        if (frame->height > tallest) {
            tallest = frame->height;
        }
        totalExposure += frame->exposure;
    }
    i64 height = (tallest * modeFactor(mode)) / 100;
    if (height < 1) {
        height = 1;
    }
    i64 pixels = width * height;
    i64 meanExposure = totalExposure / static_cast<i64>(picked.size());
    i64 spread = 0;
    i64 twist = 0;
    for (const Frame* frame : picked) {
        i64 exposureGap = frame->exposure - meanExposure;
        i64 rotationGap = frame->rotation;
        spread += exposureGap < 0 ? -exposureGap : exposureGap;
        twist += rotationGap < 0 ? -rotationGap : rotationGap;
    }
    spread /= static_cast<i64>(picked.size());
    twist /= static_cast<i64>(picked.size());
    i64 penalty = spread * 2 + twist * 3 + (100 - minimumOverlap) * 5;
    i64 quality = clampValue(10000 - penalty, 0, 10000);
    Project project;
    project.id = projectArg->value;
    project.band = modeBand(mode);
    project.mode = mode;
    project.width = width;
    project.height = height;
    project.pixels = pixels;
    project.quality = quality;
    project.grade = gradeFor(quality);
    project.frameIds = ids;
    Status status = registry.addProject(project);
    if (status != Status::Ok) {
        return status;
    }
    line = "OK STITCH project=" + project.id + " band=" + project.band +
           " width=" + std::to_string(width) + " height=" + std::to_string(height) +
           " pixels=" + std::to_string(pixels) + " quality=" + std::to_string(quality) +
           " grade=" + project.grade + " frames=" + std::to_string(ids.size());
    return Status::Ok;
}

} // namespace

Status dispatch(const std::string& command, const Args& args, Registry& registry, std::string& line) {
    if (command == "REGISTER") {
        return doRegister(args, registry, line);
    }
    if (command == "UPDATE") {
        return doUpdate(args, registry, line);
    }
    if (command == "REMOVE") {
        return doRemove(args, registry, line);
    }
    if (command == "STITCH") {
        return doStitch(args, registry, line);
    }
    return Status::Unknown;
}

} // namespace engine
