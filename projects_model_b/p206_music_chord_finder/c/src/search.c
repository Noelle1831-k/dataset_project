#include "common.h"

typedef struct {
    int key;
    bool descending;
} SortSpec;

static bool known_filter_key(const char *key) {
    static const char *keys[] = {
        "chord", "quality", "min_beats", "max_beats", "min_velocity",
        "max_velocity", "sort", "dir", "limit"};
    size_t total = sizeof keys / sizeof keys[0];
    for (size_t i = 0; i < total; ++i) {
        if (strcmp(keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

static int sort_key_index(const char *key) {
    if (strcmp(key, "id") == 0) {
        return 0;
    }
    if (strcmp(key, "chord") == 0) {
        return 1;
    }
    if (strcmp(key, "beats") == 0) {
        return 2;
    }
    if (strcmp(key, "velocity") == 0) {
        return 3;
    }
    return -1;
}

static bool read_range(const ArgList *args, const char *low_key,
                       const char *high_key, int64_t *low, int64_t *high) {
    *low = 0;
    *high = 9999;
    const char *low_text = lex_get(args, low_key);
    const char *high_text = lex_get(args, high_key);
    if (low_text != NULL && !lex_parse_int(low_text, 0, 9999, low)) {
        return false;
    }
    if (high_text != NULL && !lex_parse_int(high_text, 0, 9999, high)) {
        return false;
    }
    return *low <= *high;
}

static int primary_compare(const Event *left, const Event *right, int key) {
    int64_t a = 0;
    int64_t b = 0;
    if (key == 1) {
        int cmp = strcmp(left->chord, right->chord);
        return cmp < 0 ? -1 : (cmp > 0 ? 1 : 0);
    }
    if (key == 0) {
        a = left->id;
        b = right->id;
    } else if (key == 2) {
        a = left->beats;
        b = right->beats;
    } else {
        a = left->velocity;
        b = right->velocity;
    }
    return a < b ? -1 : (a > b ? 1 : 0);
}

static bool event_before(const Event *left, const Event *right, const SortSpec *spec) {
    int cmp = primary_compare(left, right, spec->key);
    if (cmp != 0) {
        return spec->descending ? cmp > 0 : cmp < 0;
    }
    return left->id < right->id;
}

void srch_filter(const Event *events, int count, const ArgList *args, Outcome *out) {
    for (int i = 0; i < args->count; ++i) {
        if (!known_filter_key(args->items[i].key)) {
            out_error(out, ST_BAD_ARG);
            return;
        }
    }
    const char *sort_text = lex_get(args, "sort");
    const char *dir_text = lex_get(args, "dir");
    int key = sort_text == NULL ? 0 : sort_key_index(sort_text);
    if (key < 0 || (dir_text != NULL && strcmp(dir_text, "asc") != 0
                    && strcmp(dir_text, "desc") != 0)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t limit = 20;
    const char *limit_text = lex_get(args, "limit");
    if (limit_text != NULL && !lex_parse_int(limit_text, 1, 50, &limit)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    char token_buf[12];
    if ((lex_has(args, "chord") && dom_token("chord", lex_get(args, "chord"),
                                             token_buf, sizeof token_buf) != ST_OK)
        || (lex_has(args, "quality") && dom_token("quality", lex_get(args, "quality"),
                                                   token_buf, sizeof token_buf) != ST_OK)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t low_beats = 0;
    int64_t high_beats = 0;
    int64_t low_velocity = 0;
    int64_t high_velocity = 0;
    if (!read_range(args, "min_beats", "max_beats", &low_beats, &high_beats)
        || !read_range(args, "min_velocity", "max_velocity", &low_velocity,
                       &high_velocity)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    Event rows[MAX_EVENTS];
    int total = 0;
    for (int i = 0; i < count; ++i) {
        const char *chord = lex_get(args, "chord");
        const char *quality = lex_get(args, "quality");
        if ((chord != NULL && strcmp(events[i].chord, chord) != 0)
            || (quality != NULL && strcmp(events[i].quality, quality) != 0)
            || events[i].beats < low_beats || events[i].beats > high_beats
            || events[i].velocity < low_velocity || events[i].velocity > high_velocity) {
            continue;
        }
        rows[total++] = events[i];
    }
    SortSpec spec;
    spec.key = key;
    spec.descending = dir_text != NULL && strcmp(dir_text, "desc") == 0;
    for (int i = 1; i < total; ++i) {
        Event current = rows[i];
        int j = i;
        while (j > 0 && event_before(&current, &rows[j - 1], &spec)) {
            rows[j] = rows[j - 1];
            --j;
        }
        rows[j] = current;
    }
    int shown = total < (int)limit ? total : (int)limit;
    char line[LINE_CAP];
    snprintf(line, sizeof line, "FILTER matched=%d shown=%d", total, shown);
    out_ok(out);
    out_line(out, line);
    for (int i = 0; i < shown; ++i) {
        char rendered[LINE_CAP];
        dom_render(&rows[i], rendered, sizeof rendered);
        out_line(out, rendered);
    }
}
