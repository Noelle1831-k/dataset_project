#include "common.h"

typedef struct {
    const Track *track;
    Keyframe key;
} Row;

static int sort_mode;
static int sort_direction;

static int compare_rows(const void *left_ptr, const void *right_ptr)
{
    const Row *left = left_ptr;
    const Row *right = right_ptr;
    int result = 0;
    if (sort_mode == 0) {
        if (left->key.frame != right->key.frame) {
            result = left->key.frame < right->key.frame ? -1 : 1;
        } else {
            result = strcmp(left->track->name, right->track->name);
        }
    } else if (sort_mode == 1) {
        if (left->key.value != right->key.value) {
            result = left->key.value < right->key.value ? -1 : 1;
        } else {
            result = strcmp(left->track->name, right->track->name);
            if (result == 0 && left->key.frame != right->key.frame) {
                result = left->key.frame < right->key.frame ? -1 : 1;
            }
        }
    } else {
        result = strcmp(left->track->name, right->track->name);
        if (result == 0 && left->key.frame != right->key.frame) {
            result = left->key.frame < right->key.frame ? -1 : 1;
        }
    }
    return sort_direction * result;
}

StatusCode srch_filter(const Registry *registry, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"track", "easing", "frame_min",
        "frame_max", "value_min", "value_max", "sort", "order", "limit"};
    static const char *const choices_sort[] = {"frame", "value", "track"};
    static const char *const choices_order[] = {"asc", "desc"};
    static const char *const EASINGS[] = {"linear", "ease_in", "ease_out",
        "ease_in_out"};
    StatusCode status = lex_validate_args(args, allowed, 9, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *track_text = lex_arg_get(args, "track");
    const char *easing_text = lex_arg_get(args, "easing");
    char wanted[MAX_NAME + 1];
    if (track_text != NULL) {
        status = lex_decode_name(track_text, wanted);
        if (status != ST_OK) {
            return status;
        }
    }
    int easing = 0;
    if (easing_text != NULL) {
        status = lex_decode_enum(easing_text, EASINGS, 4, &easing);
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t fmin = 0, fmax = 10000, vmin = 0, vmax = 10000;
    status = lex_decode_int(lex_arg_get(args, "frame_min") == NULL ? "0" :
                            lex_arg_get(args, "frame_min"), 0, 10000, &fmin);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_arg_get(args, "frame_max") == NULL ? "10000" :
                            lex_arg_get(args, "frame_max"), 0, 10000, &fmax);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_arg_get(args, "value_min") == NULL ? "0" :
                            lex_arg_get(args, "value_min"), 0, 10000, &vmin);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_arg_get(args, "value_max") == NULL ? "10000" :
                            lex_arg_get(args, "value_max"), 0, 10000, &vmax);
    if (status != ST_OK) return status;
    if (fmin > fmax || vmin > vmax) {
        return ST_RANGE;
    }
    int sort_index = 0;
    int order_index = 0;
    status = lex_decode_enum(lex_arg_get(args, "sort") == NULL ? "frame" :
                             lex_arg_get(args, "sort"), choices_sort, 3, &sort_index);
    if (status != ST_OK) return status;
    status = lex_decode_enum(lex_arg_get(args, "order") == NULL ? "asc" :
                             lex_arg_get(args, "order"), choices_order, 2, &order_index);
    if (status != ST_OK) return status;
    int64_t limit = 1000;
    status = lex_decode_int(lex_arg_get(args, "limit") == NULL ? "1000" :
                            lex_arg_get(args, "limit"), 1, 10000, &limit);
    if (status != ST_OK) return status;

    int matches = 0;
    for (int t = 0; t < registry->count; ++t) {
        const Track *track = &registry->tracks[t];
        if (track_text != NULL && strcmp(track->name, wanted) != 0) continue;
        for (int k = 0; k < track->key_count; ++k) {
            const Keyframe *key = &track->keys[k];
            if (easing_text != NULL && key->easing != (EasingCode)easing) continue;
            if (key->frame < fmin || key->frame > fmax) continue;
            if (key->value < vmin || key->value > vmax) continue;
            ++matches;
        }
    }
    Row *rows = NULL;
    if (matches > 0) {
        rows = malloc((size_t)matches * sizeof(Row));
        if (rows == NULL) return ST_INTERNAL;
    }
    int used = 0;
    for (int t = 0; t < registry->count; ++t) {
        const Track *track = &registry->tracks[t];
        if (track_text != NULL && strcmp(track->name, wanted) != 0) continue;
        for (int k = 0; k < track->key_count; ++k) {
            const Keyframe *key = &track->keys[k];
            if (easing_text != NULL && key->easing != (EasingCode)easing) continue;
            if (key->frame < fmin || key->frame > fmax) continue;
            if (key->value < vmin || key->value > vmax) continue;
            rows[used].track = track;
            rows[used].key = *key;
            ++used;
        }
    }
    sort_mode = sort_index;
    sort_direction = order_index == 0 ? 1 : -1;
    if (used > 1) qsort(rows, (size_t)used, sizeof(Row), compare_rows);
    int selected = used;
    if (selected > limit) selected = (int)limit;
    if (!lines_push(out, "FILTER count=%d", selected)) {
        free(rows);
        return ST_INTERNAL;
    }
    for (int i = 0; i < selected; ++i) {
        if (!lines_push(out, "TRACK %s FRAME %" PRId64 " VALUE %" PRId64
                        " EASING %s", rows[i].track->name, rows[i].key.frame,
                        rows[i].key.value, dom_easing_name(rows[i].key.easing))) {
            free(rows);
            return ST_INTERNAL;
        }
    }
    free(rows);
    return ST_OK;
}
