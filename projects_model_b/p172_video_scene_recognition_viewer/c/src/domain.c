#include "common.h"

const char *dom_status_error(StatusCode status) {
    switch (status) {
    case ST_SYNTAX:
        return "ERR SYNTAX";
    case ST_BAD_ARG:
        return "ERR ARG";
    case ST_DUPLICATE:
        return "ERR DUP";
    case ST_NOT_FOUND:
        return "ERR NOTFOUND";
    case ST_RANGE:
        return "ERR RANGE";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_COMMAND:
        return "ERR CMD";
    case ST_OK:
        return "";
    }
    return "ERR ARG";
}

void dom_build_scene(Scene *scene, const char *ident, int64_t start, int64_t end,
                     int64_t score, const char *label) {
    snprintf(scene->ident, sizeof(scene->ident), "%s", ident);
    scene->start = start;
    scene->end = end;
    scene->score = score;
    snprintf(scene->label, sizeof(scene->label), "%s", label);
}

StatusCode dom_validate_scene(const Scene *scene) {
    if (scene->start < 0 || scene->end <= scene->start || scene->end > 1000000000LL) {
        return ST_RANGE;
    }
    if (scene->score < 0 || scene->score > 10000) {
        return ST_RANGE;
    }
    return ST_OK;
}

SceneRecord dom_scene_record(const Scene *scene) {
    SceneRecord record;
    snprintf(record.ident, sizeof(record.ident), "%s", scene->ident);
    record.start = scene->start;
    record.end = scene->end;
    record.score = scene->score;
    snprintf(record.label, sizeof(record.label), "%s", scene->label);
    return record;
}

Scene dom_scene_from_record(const char *ident, const SceneRecord *record) {
    Scene scene;
    dom_build_scene(&scene, ident, record->start, record->end, record->score, record->label);
    return scene;
}

const char *dom_score_band(int64_t score) {
    if (score >= 8500) {
        return "HIGH";
    }
    if (score >= 5000) {
        return "MEDIUM";
    }
    return "LOW";
}
