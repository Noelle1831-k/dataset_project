#include "common.hpp"

using namespace std;
using namespace engine;

string engine::dom_status_error(Status status) {
    if (status == Status::Syntax) {
        return "ERR SYNTAX";
    }
    if (status == Status::BadArg) {
        return "ERR ARG";
    }
    if (status == Status::Duplicate) {
        return "ERR DUP";
    }
    if (status == Status::NotFound) {
        return "ERR NOTFOUND";
    }
    if (status == Status::Range) {
        return "ERR RANGE";
    }
    if (status == Status::Empty) {
        return "ERR EMPTY";
    }
    if (status == Status::Command) {
        return "ERR CMD";
    }
    return "";
}

Scene engine::dom_build_scene(const string &ident, i64 start, i64 end, i64 score,
                              const string &label) {
    Scene scene;
    scene.ident = ident;
    scene.start = start;
    scene.end = end;
    scene.score = score;
    scene.label = label;
    return scene;
}

Status engine::dom_validate_scene(const Scene &scene) {
    if (scene.start < MIN_START || scene.end <= scene.start || scene.end > MAX_END) {
        return Status::Range;
    }
    if (scene.score < MIN_SCORE || scene.score > MAX_SCORE) {
        return Status::Range;
    }
    return Status::Ok;
}

SceneRecord engine::dom_scene_record(const Scene &scene) {
    SceneRecord record;
    record.start = scene.start;
    record.end = scene.end;
    record.score = scene.score;
    record.label = scene.label;
    return record;
}

Scene engine::dom_scene_from_record(const string &ident, const SceneRecord &record) {
    return dom_build_scene(ident, record.start, record.end, record.score, record.label);
}

string engine::dom_score_band(i64 score) {
    if (score >= 8500) {
        return "HIGH";
    }
    if (score >= 5000) {
        return "MEDIUM";
    }
    return "LOW";
}
