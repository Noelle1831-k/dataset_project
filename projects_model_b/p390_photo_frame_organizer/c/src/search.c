#include "common.h"

static int64_t srch_number(const Frame *frame, const char *key) {
    if (strcmp(key, "rating") == 0) return frame->rating;
    if (strcmp(key, "width") == 0) return frame->width;
    if (strcmp(key, "height") == 0) return frame->height;
    if (strcmp(key, "area") == 0) return dom_area(frame);
    return 0;
}

StatusCode srch_decode_version(const char *text, int64_t *version) {
    return lex_decode_int(text, 0, 100000, version);
}

StatusCode srch_parse_filter(const PairList *pairs, FilterSpec *spec) {
    memset(spec, 0, sizeof(FilterSpec));
    spec->min_width = -1;
    spec->max_width = -1;
    spec->min_height = -1;
    spec->max_height = -1;
    spec->min_rating = -1;
    spec->max_rating = -1;
    spec->min_area = -1;
    spec->max_area = -1;
    spec->limit = 50;
    snprintf(spec->sort_key, sizeof(spec->sort_key), "%s", "id");
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->keys[index];
        bool known = strcmp(key, "theme") == 0 || strcmp(key, "status") == 0 ||
            strcmp(key, "tag") == 0 || strcmp(key, "min_width") == 0 ||
            strcmp(key, "max_width") == 0 || strcmp(key, "min_height") == 0 ||
            strcmp(key, "max_height") == 0 || strcmp(key, "min_rating") == 0 ||
            strcmp(key, "max_rating") == 0 || strcmp(key, "min_area") == 0 ||
            strcmp(key, "max_area") == 0 || strcmp(key, "sort") == 0 ||
            strcmp(key, "order") == 0 || strcmp(key, "limit") == 0;
        if (!known) return ST_BAD_ARG;
    }
    const char *value = lex_pair_get(pairs, "theme");
    if (value != NULL && lex_decode_token(value, FRAME_THEME_MAX, spec->theme,
                                          sizeof(spec->theme)) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "status");
    if (value != NULL) {
        snprintf(spec->status, sizeof(spec->status), "%s", value);
        if (!dom_status_valid(spec->status)) return ST_BAD_ARG;
    }
    value = lex_pair_get(pairs, "tag");
    if (value != NULL && lex_decode_token(value, FRAME_TAG_LEN, spec->tag,
                                          sizeof(spec->tag)) != ST_OK) return ST_BAD_ARG;
    struct Bound { const char *key; int64_t low; int64_t high; int64_t *slot; };
    struct Bound bounds[] = {
        {"min_width", 1, 2000, &spec->min_width}, {"max_width", 1, 2000, &spec->max_width},
        {"min_height", 1, 2000, &spec->min_height}, {"max_height", 1, 2000, &spec->max_height},
        {"min_rating", 0, 100, &spec->min_rating}, {"max_rating", 0, 100, &spec->max_rating},
        {"min_area", 1, 4000000, &spec->min_area}, {"max_area", 1, 4000000, &spec->max_area},
        {"limit", 0, 100, &spec->limit},
    };
    for (size_t index = 0; index < sizeof(bounds) / sizeof(bounds[0]); ++index) {
        value = lex_pair_get(pairs, bounds[index].key);
        if (value != NULL && lex_decode_int(value, bounds[index].low, bounds[index].high,
                                            bounds[index].slot) != ST_OK) return ST_BAD_ARG;
    }
    value = lex_pair_get(pairs, "sort");
    if (value != NULL) snprintf(spec->sort_key, sizeof(spec->sort_key), "%s", value);
    if (strcmp(spec->sort_key, "id") != 0 && strcmp(spec->sort_key, "rating") != 0 &&
        strcmp(spec->sort_key, "width") != 0 && strcmp(spec->sort_key, "height") != 0 &&
        strcmp(spec->sort_key, "area") != 0) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "order");
    if (value != NULL) {
        if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) return ST_BAD_ARG;
        spec->descending = strcmp(value, "desc") == 0;
    }
    return ST_OK;
}

bool srch_matches(const Frame *frame, const FilterSpec *spec) {
    if (spec->theme[0] != '\0' && strcmp(frame->theme, spec->theme) != 0) return false;
    if (spec->status[0] != '\0' && strcmp(frame->status, spec->status) != 0) return false;
    if (spec->tag[0] != '\0') {
        bool present = false;
        for (int index = 0; index < frame->tag_count; ++index) {
            if (strcmp(frame->tags[index], spec->tag) == 0) present = true;
        }
        if (!present) return false;
    }
    if (spec->min_width >= 0 && frame->width < spec->min_width) return false;
    if (spec->max_width >= 0 && frame->width > spec->max_width) return false;
    if (spec->min_height >= 0 && frame->height < spec->min_height) return false;
    if (spec->max_height >= 0 && frame->height > spec->max_height) return false;
    if (spec->min_rating >= 0 && frame->rating < spec->min_rating) return false;
    if (spec->max_rating >= 0 && frame->rating > spec->max_rating) return false;
    if (spec->min_area >= 0 && dom_area(frame) < spec->min_area) return false;
    if (spec->max_area >= 0 && dom_area(frame) > spec->max_area) return false;
    return true;
}

static int srch_compare(const Frame *left, const Frame *right, const FilterSpec *spec) {
    int direction = spec->descending ? -1 : 1;
    if (strcmp(spec->sort_key, "id") == 0) return strcmp(left->id, right->id) * direction;
    int64_t a = srch_number(left, spec->sort_key);
    int64_t b = srch_number(right, spec->sort_key);
    if (a != b) return (a < b ? -1 : 1) * direction;
    return strcmp(left->id, right->id);
}

size_t srch_filter(const Frame *frames, size_t count, const FilterSpec *spec,
                   Frame *output, size_t capacity) {
    size_t used = 0;
    for (size_t index = 0; index < count && used < capacity; ++index) {
        if (srch_matches(&frames[index], spec)) output[used++] = frames[index];
    }
    for (size_t index = 1; index < used; ++index) {
        Frame held = output[index];
        size_t cursor = index;
        while (cursor > 0 && srch_compare(&held, &output[cursor - 1], spec) < 0) {
            output[cursor] = output[cursor - 1];
            cursor -= 1;
        }
        output[cursor] = held;
    }
    if ((size_t)spec->limit < used) used = (size_t)spec->limit;
    return used;
}

StatusCode srch_parse_leaderboard(const PairList *pairs, char *metric, size_t capacity,
                                  int64_t *top) {
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->keys[index];
        if (strcmp(key, "metric") != 0 && strcmp(key, "top") != 0) return ST_BAD_ARG;
    }
    const char *value = lex_pair_get(pairs, "metric");
    snprintf(metric, capacity, "%s", value == NULL ? "rating" : value);
    if (strcmp(metric, "rating") != 0 && strcmp(metric, "area") != 0 &&
        strcmp(metric, "width") != 0 && strcmp(metric, "height") != 0) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "top");
    *top = 3;
    if (value != NULL && lex_decode_int(value, 1, ops_leaderboard_top_max(), top) != ST_OK) return ST_BAD_ARG;
    return ST_OK;
}

size_t srch_rank(const Frame *frames, size_t count, const char *metric, int64_t top,
                 RankRow *rows, size_t capacity) {
    size_t used = 0;
    for (size_t index = 0; index < count && used < capacity; ++index) {
        rows[used].position = 0;
        rows[used].frame = frames[index];
        rows[used].value = srch_number(&frames[index], metric);
        used += 1;
    }
    for (size_t index = 1; index < used; ++index) {
        RankRow held = rows[index];
        size_t cursor = index;
        while (cursor > 0) {
            RankRow *prior = &rows[cursor - 1];
            bool later = prior->value < held.value ||
                (prior->value == held.value && strcmp(prior->frame.id, held.frame.id) > 0);
            if (!later) break;
            rows[cursor] = *prior;
            cursor -= 1;
        }
        rows[cursor] = held;
    }
    if ((size_t)top < used) used = (size_t)top;
    for (size_t index = 0; index < used; ++index) rows[index].position = (int64_t)index + 1;
    return used;
}
