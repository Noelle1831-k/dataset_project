#include "app.h"

void plan_dimensions(int src_w, int src_h, int box_w, int box_h,
                     const char *mode, int *out_w, int *out_h) {
    if (strcmp(mode, "FIT") == 0) {
        long long scale_w = (long long)box_w * 10000 / src_w;
        long long scale_h = (long long)box_h * 10000 / src_h;
        long long scale = scale_w < scale_h ? scale_w : scale_h;
        long long width = (long long)src_w * scale / 10000;
        long long height = (long long)src_h * scale / 10000;
        if (width < 1) {
            width = 1;
        }
        if (height < 1) {
            height = 1;
        }
        *out_w = (int)width;
        *out_h = (int)height;
        return;
    }
    *out_w = box_w;
    *out_h = box_h;
}

static const char *apply_add(State *state, const char *argv[],
                             char *result, size_t capacity) {
    int image_id = 0;
    int src_w = 0;
    int src_h = 0;
    int box_w = 0;
    int box_h = 0;
    int out_w = 0;
    int out_h = 0;
    char fmt[8];
    const char *error = parse_id(argv[0], &image_id);
    if (error != NULL) {
        return error;
    }
    error = parse_format(argv[1], fmt);
    if (error != NULL) {
        return error;
    }
    error = parse_dimension(argv[2], &src_w);
    if (error != NULL) {
        return error;
    }
    error = parse_dimension(argv[3], &src_h);
    if (error != NULL) {
        return error;
    }
    error = parse_dimension(argv[4], &box_w);
    if (error != NULL) {
        return error;
    }
    error = parse_dimension(argv[5], &box_h);
    if (error != NULL) {
        return error;
    }
    if (table_find(&state->table, image_id) >= 0) {
        return "DUPLICATE_ID";
    }
    plan_dimensions(src_w, src_h, box_w, box_h, "FIT", &out_w, &out_h);
    Image item = make_image(image_id, fmt, src_w, src_h, box_w, box_h, out_w, out_h);
    if (!table_insert(&state->table, &item)) {
        return "CAPACITY";
    }
    snprintf(result, capacity, "ADD %d %d %d", image_id, out_w, out_h);
    return NULL;
}

static const char *apply_set(State *state, const char *argv[],
                             char *result, size_t capacity) {
    int image_id = 0;
    char mode[12];
    char algo[12];
    int out_w = 0;
    int out_h = 0;
    int index = 0;
    Image *item = NULL;
    const char *error = parse_id(argv[0], &image_id);
    if (error != NULL) {
        return error;
    }
    error = parse_mode(argv[1], mode);
    if (error != NULL) {
        return error;
    }
    error = parse_algo(argv[2], algo);
    if (error != NULL) {
        return error;
    }
    index = table_find(&state->table, image_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    item = table_at(&state->table, index);
    snprintf(item->mode, sizeof(item->mode), "%s", mode);
    snprintf(item->algo, sizeof(item->algo), "%s", algo);
    plan_dimensions(item->src_w, item->src_h, item->box_w, item->box_h,
                    mode, &out_w, &out_h);
    item->out_w = out_w;
    item->out_h = out_h;
    snprintf(item->status, sizeof(item->status), "PENDING");
    item->out_bytes = 0;
    item->saved = 0;
    snprintf(result, capacity, "SET %d %s %s %d %d",
             image_id, mode, algo, out_w, out_h);
    return NULL;
}

static const char *apply_resize(State *state, const char *argv[],
                                char *result, size_t capacity) {
    int image_id = 0;
    int index = 0;
    Image *item = NULL;
    const char *error = parse_id(argv[0], &image_id);
    if (error != NULL) {
        return error;
    }
    index = table_find(&state->table, image_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    item = table_at(&state->table, index);
    if (strcmp(item->status, "DONE") == 0) {
        return "ALREADY_DONE";
    }
    item->out_bytes = image_estimate_bytes(item);
    item->saved = image_source_bytes(item) - item->out_bytes;
    snprintf(item->status, sizeof(item->status), "DONE");
    snprintf(result, capacity, "RESIZE %d %d %d %lld %lld",
             image_id, item->out_w, item->out_h, item->out_bytes, item->saved);
    return NULL;
}

static const char *apply_delete(State *state, const char *argv[],
                                char *result, size_t capacity) {
    int image_id = 0;
    int index = 0;
    const char *error = parse_id(argv[0], &image_id);
    if (error != NULL) {
        return error;
    }
    index = table_find(&state->table, image_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    table_remove(&state->table, index);
    snprintf(result, capacity, "DEL %d", image_id);
    return NULL;
}

const char *mutation_apply(State *state, const char *command,
                           const char *argv[], int argc,
                           char *result, size_t capacity) {
    if (argc < 0) {
        return "ARG_COUNT";
    }
    if (strcmp(command, "ADD") == 0) {
        return apply_add(state, argv, result, capacity);
    }
    if (strcmp(command, "SET") == 0) {
        return apply_set(state, argv, result, capacity);
    }
    if (strcmp(command, "RESIZE") == 0) {
        return apply_resize(state, argv, result, capacity);
    }
    return apply_delete(state, argv, result, capacity);
}
