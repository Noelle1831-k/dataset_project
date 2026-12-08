#include "common.h"

typedef struct {
    const char *name;
    int64_t low;
    int64_t high;
    int64_t fallback;
    bool required;
} FieldSpec;

static const FieldSpec FRAME_FIELDS[6] = {
    {"width", 1, 20000, 0, true},
    {"height", 1, 20000, 0, true},
    {"exposure", 0, 10000, 5000, false},
    {"rotation", -180, 180, 0, false},
    {"overlap", 0, 100, 20, false},
    {"tint", -100, 100, 0, false},
};

static bool only_keys(const Args *args, const char *const *allowed, int allowed_count) {
    for (int i = 0; i < args->count; ++i) {
        bool found = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(args->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

static StatusCode op_register(const Args *args, Registry *registry, char *out, size_t capacity) {
    static const char *const allowed[] = {"id", "width", "height", "exposure", "rotation", "overlap", "tint"};
    if (!only_keys(args, allowed, 7)) {
        return ST_BAD_ARG;
    }
    const Arg *id_arg = lex_find_arg(args, "id");
    if (id_arg == NULL || !lex_valid_tag(id_arg->value)) {
        return ST_BAD_ARG;
    }
    Frame frame;
    memset(&frame, 0, sizeof(frame));
    memcpy(frame.id, id_arg->value, strlen(id_arg->value) + 1);
    for (int i = 0; i < 6; ++i) {
        int64_t value = FRAME_FIELDS[i].fallback;
        StatusCode status = lex_read_int(args, FRAME_FIELDS[i].name, FRAME_FIELDS[i].required,
                                         FRAME_FIELDS[i].fallback, &value);
        if (status != ST_OK) {
            return status;
        }
        if (!dom_in_range(value, FRAME_FIELDS[i].low, FRAME_FIELDS[i].high)) {
            return ST_RANGE;
        }
        if (strcmp(FRAME_FIELDS[i].name, "width") == 0) {
            frame.width = value;
        } else if (strcmp(FRAME_FIELDS[i].name, "height") == 0) {
            frame.height = value;
        } else if (strcmp(FRAME_FIELDS[i].name, "exposure") == 0) {
            frame.exposure = value;
        } else if (strcmp(FRAME_FIELDS[i].name, "rotation") == 0) {
            frame.rotation = value;
        } else if (strcmp(FRAME_FIELDS[i].name, "overlap") == 0) {
            frame.overlap = value;
        } else {
            frame.tint = value;
        }
    }
    StatusCode status = reg_add_frame(registry, &frame);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity, "OK REGISTER id=%s frames=%d", frame.id, reg_frame_count(registry));
    return ST_OK;
}

static StatusCode op_update(const Args *args, Registry *registry, char *out, size_t capacity) {
    static const char *const allowed[] = {"id", "exposure", "rotation", "tint"};
    if (!only_keys(args, allowed, 4)) {
        return ST_BAD_ARG;
    }
    const Arg *id_arg = lex_find_arg(args, "id");
    if (id_arg == NULL || !lex_valid_tag(id_arg->value)) {
        return ST_BAD_ARG;
    }
    Frame *frame = reg_find_frame(registry, id_arg->value);
    if (frame == NULL) {
        return ST_NOT_FOUND;
    }
    int changed = 0;
    static const char *const edit_names[3] = {"exposure", "rotation", "tint"};
    static const int64_t edit_lows[3] = {0, -180, -100};
    static const int64_t edit_highs[3] = {10000, 180, 100};
    for (int i = 0; i < 3; ++i) {
        if (lex_find_arg(args, edit_names[i]) == NULL) {
            continue;
        }
        int64_t value = 0;
        StatusCode status = lex_read_int(args, edit_names[i], false, 0, &value);
        if (status != ST_OK) {
            return status;
        }
        if (!dom_in_range(value, edit_lows[i], edit_highs[i])) {
            return ST_RANGE;
        }
        if (strcmp(edit_names[i], "exposure") == 0) {
            frame->exposure = value;
        } else if (strcmp(edit_names[i], "rotation") == 0) {
            frame->rotation = value;
        } else {
            frame->tint = value;
        }
        changed++;
    }
    if (changed == 0) {
        return ST_BAD_ARG;
    }
    snprintf(out, capacity, "OK UPDATE id=%s exposure=%" PRId64 " rotation=%" PRId64 " tint=%" PRId64,
             frame->id, frame->exposure, frame->rotation, frame->tint);
    return ST_OK;
}

static StatusCode op_remove(const Args *args, Registry *registry, char *out, size_t capacity) {
    static const char *const allowed[] = {"id"};
    if (!only_keys(args, allowed, 1)) {
        return ST_BAD_ARG;
    }
    const Arg *id_arg = lex_find_arg(args, "id");
    if (id_arg == NULL || !lex_valid_tag(id_arg->value)) {
        return ST_BAD_ARG;
    }
    StatusCode status = reg_remove_frame(registry, id_arg->value);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity, "OK REMOVE id=%s remaining=%d", id_arg->value,
             reg_frame_count(registry));
    return ST_OK;
}

static StatusCode op_stitch(const Args *args, Registry *registry, char *out, size_t capacity) {
    static const char *const allowed[] = {"project", "frames", "mode"};
    if (!only_keys(args, allowed, 3)) {
        return ST_BAD_ARG;
    }
    const Arg *project_arg = lex_find_arg(args, "project");
    if (project_arg == NULL || !lex_valid_tag(project_arg->value)) {
        return ST_BAD_ARG;
    }
    const Arg *frames_arg = lex_find_arg(args, "frames");
    char ids[P387_MAX_PLAN_FRAMES][17];
    int id_count = 0;
    StatusCode status = lex_split_ids(frames_arg == NULL ? "" : frames_arg->value, ids,
                                      P387_MAX_PLAN_FRAMES, &id_count);
    if (status != ST_OK || id_count < 2 || id_count > P387_MAX_PLAN_FRAMES) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < id_count; ++i) {
        for (int j = i + 1; j < id_count; ++j) {
            if (strcmp(ids[i], ids[j]) == 0) {
                return ST_DUPLICATE;
            }
        }
    }
    char mode[8] = "linear";
    const Arg *mode_arg = lex_find_arg(args, "mode");
    if (mode_arg != NULL) {
        if (strlen(mode_arg->value) >= sizeof(mode)) {
            return ST_BAD_ARG;
        }
        memcpy(mode, mode_arg->value, strlen(mode_arg->value) + 1);
        lex_lower(mode);
    }
    if (!dom_valid_mode(mode)) {
        return ST_BAD_ARG;
    }
    Frame *picked[P387_MAX_PLAN_FRAMES];
    for (int i = 0; i < id_count; ++i) {
        if (!lex_valid_tag(ids[i])) {
            return ST_BAD_ARG;
        }
        picked[i] = reg_find_frame(registry, ids[i]);
        if (picked[i] == NULL) {
            return ST_NOT_FOUND;
        }
    }
    int64_t width = picked[0]->width;
    int64_t minimum_overlap = 100;
    for (int i = 1; i < id_count; ++i) {
        int64_t span = (picked[i]->width * (100 - picked[i]->overlap)) / 100;
        if (span < 1) {
            span = 1;
        }
        width += span;
        if (picked[i]->overlap < minimum_overlap) {
            minimum_overlap = picked[i]->overlap;
        }
    }
    int64_t tallest = 0;
    int64_t total_exposure = 0;
    for (int i = 0; i < id_count; ++i) {
        if (picked[i]->height > tallest) {
            tallest = picked[i]->height;
        }
        total_exposure += picked[i]->exposure;
    }
    int64_t height = (tallest * dom_mode_factor(mode)) / 100;
    if (height < 1) {
        height = 1;
    }
    int64_t pixels = width * height;
    int64_t mean_exposure = total_exposure / (int64_t)id_count;
    int64_t spread = 0;
    int64_t twist = 0;
    for (int i = 0; i < id_count; ++i) {
        int64_t exposure_gap = picked[i]->exposure - mean_exposure;
        int64_t rotation_gap = picked[i]->rotation;
        spread += exposure_gap < 0 ? -exposure_gap : exposure_gap;
        twist += rotation_gap < 0 ? -rotation_gap : rotation_gap;
    }
    spread /= (int64_t)id_count;
    twist /= (int64_t)id_count;
    int64_t penalty = spread * 2 + twist * 3 + (100 - minimum_overlap) * 5;
    int64_t quality = dom_clamp(10000 - penalty, 0, 10000);
    Project project;
    memset(&project, 0, sizeof(project));
    memcpy(project.id, project_arg->value, strlen(project_arg->value) + 1);
    memcpy(project.mode, mode, strlen(mode) + 1);
    memcpy(project.band, dom_mode_band(mode), strlen(dom_mode_band(mode)) + 1);
    memcpy(project.grade, dom_grade(quality), strlen(dom_grade(quality)) + 1);
    project.width = width;
    project.height = height;
    project.pixels = pixels;
    project.quality = quality;
    project.frame_count = id_count;
    for (int i = 0; i < id_count; ++i) {
        memcpy(project.frame_ids[i], ids[i], strlen(ids[i]) + 1);
    }
    status = reg_add_project(registry, &project);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity,
             "OK STITCH project=%s band=%s width=%" PRId64 " height=%" PRId64
             " pixels=%" PRId64 " quality=%" PRId64 " grade=%s frames=%d",
             project.id, project.band, width, height, pixels, quality, project.grade, id_count);
    return ST_OK;
}

StatusCode ops_dispatch(const char *command, const Args *args, Registry *registry,
                        char *out, size_t capacity) {
    if (strcmp(command, "REGISTER") == 0) {
        return op_register(args, registry, out, capacity);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return op_update(args, registry, out, capacity);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return op_remove(args, registry, out, capacity);
    }
    if (strcmp(command, "STITCH") == 0) {
        return op_stitch(args, registry, out, capacity);
    }
    return ST_UNKNOWN;
}
