#include "common.h"

typedef struct {
    bool has_id;
    bool has_lang;
    bool has_min_conf;
    bool has_max_conf;
    bool has_min_offset;
    bool has_max_offset;
    char id[MAX_ID + 1];
    char lang[MAX_LANG + 1];
    int64_t min_conf;
    int64_t max_conf;
    int64_t min_offset;
    int64_t max_offset;
} Filter;

static const char *pair_get(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, key) == 0) {
            return pairs[index].value;
        }
    }
    return NULL;
}

static const char *unknown_key(const Pair *pairs, int count,
                               const char *const *allowed, int allowed_count) {
    for (int index = 0; index < count; index += 1) {
        bool found = false;
        for (int option = 0; option < allowed_count; option += 1) {
            if (strcmp(pairs[index].key, allowed[option]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "UNKNOWN_KEY";
        }
    }
    return NULL;
}

static bool accepts(const Filter *filter, const Track *track) {
    if (filter->has_id && strcmp(track->id, filter->id) != 0) {
        return false;
    }
    if (filter->has_lang && strcmp(track->lang, filter->lang) != 0) {
        return false;
    }
    if (filter->has_min_conf && track->confidence < filter->min_conf) {
        return false;
    }
    if (filter->has_max_conf && track->confidence > filter->max_conf) {
        return false;
    }
    if (filter->has_min_offset && track->offset < filter->min_offset) {
        return false;
    }
    if (filter->has_max_offset && track->offset > filter->max_offset) {
        return false;
    }
    return true;
}

Result srch_filter(const Registry *registry, const Pair *pairs, int pair_count, FILE *out) {
    static const char *allowed[] = {"id", "lang", "min_conf", "max_conf", "min_offset", "max_offset"};
    const char *bad = unknown_key(pairs, pair_count, allowed, 6);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (pair_count == 0) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    Filter filter;
    memset(&filter, 0, sizeof(filter));
    filter.min_conf = 0;
    filter.max_conf = 10000;
    filter.min_offset = MIN_OFFSET;
    filter.max_offset = MAX_OFFSET;
    const char *raw = pair_get(pairs, pair_count, "id");
    if (raw != NULL) {
        TextResult value = lex_id(raw);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_id = true;
        memcpy(filter.id, value.value, strlen(value.value) + 1);
    }
    raw = pair_get(pairs, pair_count, "lang");
    if (raw != NULL) {
        TextResult value = lex_lang(raw);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_lang = true;
        memcpy(filter.lang, value.value, strlen(value.value) + 1);
    }
    raw = pair_get(pairs, pair_count, "min_conf");
    if (raw != NULL) {
        IntResult value = lex_int(raw, 0, 10000);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_min_conf = true;
        filter.min_conf = value.value;
    }
    raw = pair_get(pairs, pair_count, "max_conf");
    if (raw != NULL) {
        IntResult value = lex_int(raw, 0, 10000);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_max_conf = true;
        filter.max_conf = value.value;
    }
    raw = pair_get(pairs, pair_count, "min_offset");
    if (raw != NULL) {
        IntResult value = lex_int(raw, MIN_OFFSET, MAX_OFFSET);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_min_offset = true;
        filter.min_offset = value.value;
    }
    raw = pair_get(pairs, pair_count, "max_offset");
    if (raw != NULL) {
        IntResult value = lex_int(raw, MIN_OFFSET, MAX_OFFSET);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        filter.has_max_offset = true;
        filter.max_offset = value.value;
    }
    if (filter.min_conf > filter.max_conf || filter.min_offset > filter.max_offset) {
        return res_error(ST_BAD_ARG, "RANGE");
    }
    int count = reg_count(registry);
    Track *sorted = NULL;
    if (count > 0) {
        sorted = malloc((size_t)count * sizeof(Track));
        if (sorted == NULL) {
            return res_error(ST_BAD_ARG, "INTERNAL");
        }
        reg_copy_sorted(registry, sorted);
    }
    int matched = 0;
    for (int index = 0; index < count; index += 1) {
        if (accepts(&filter, &sorted[index])) {
            matched += 1;
        }
    }
    fprintf(out, "OK FILTER matches=%d\n", matched);
    for (int index = 0; index < count; index += 1) {
        if (accepts(&filter, &sorted[index])) {
            met_print_track(out, &sorted[index]);
        }
    }
    free(sorted);
    return res_ok();
}

static int score_rank(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    int64_t left_score = dom_score(a);
    int64_t right_score = dom_score(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int confidence_rank(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    if (a->confidence != b->confidence) {
        return a->confidence > b->confidence ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int offset_rank(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    int64_t a_value = a->offset < 0 ? -a->offset : a->offset;
    int64_t b_value = b->offset < 0 ? -b->offset : b->offset;
    if (a_value != b_value) {
        return a_value < b_value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

Result srch_leaderboard(const Registry *registry, const Pair *pairs, int pair_count, FILE *out) {
    static const char *allowed[] = {"metric", "limit", "lang"};
    const char *bad = unknown_key(pairs, pair_count, allowed, 3);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (pair_count < 2) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    if (pair_count > 3) {
        return res_error(ST_BAD_ARG, "EXTRA_ARG");
    }
    const char *metric = pair_get(pairs, pair_count, "metric");
    const char *limit_raw = pair_get(pairs, pair_count, "limit");
    if (metric == NULL || limit_raw == NULL) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    if (strcmp(metric, "score") != 0 && strcmp(metric, "confidence") != 0
        && strcmp(metric, "offset") != 0) {
        return res_error(ST_BAD_ARG, "TYPE");
    }
    IntResult limit = lex_int(limit_raw, 1, 50);
    if (!limit.ok) {
        return res_error(ST_BAD_ARG, limit.error);
    }
    bool has_lang = false;
    char lang[MAX_LANG + 1];
    const char *lang_raw = pair_get(pairs, pair_count, "lang");
    if (lang_raw != NULL) {
        TextResult value = lex_lang(lang_raw);
        if (!value.ok) {
            return res_error(ST_BAD_ARG, value.error);
        }
        has_lang = true;
        memcpy(lang, value.value, strlen(value.value) + 1);
    }
    int total = reg_count(registry);
    Track *candidates = NULL;
    if (total > 0) {
        candidates = malloc((size_t)total * sizeof(Track));
        if (candidates == NULL) {
            return res_error(ST_BAD_ARG, "INTERNAL");
        }
        reg_copy_sorted(registry, candidates);
    }
    int kept = 0;
    for (int index = 0; index < total; index += 1) {
        if (!has_lang || strcmp(candidates[index].lang, lang) == 0) {
            candidates[kept] = candidates[index];
            kept += 1;
        }
    }
    if (kept > 1) {
        if (strcmp(metric, "score") == 0) {
            qsort(candidates, (size_t)kept, sizeof(Track), score_rank);
        } else if (strcmp(metric, "confidence") == 0) {
            qsort(candidates, (size_t)kept, sizeof(Track), confidence_rank);
        } else {
            qsort(candidates, (size_t)kept, sizeof(Track), offset_rank);
        }
    }
    int shown = kept;
    if ((int64_t)shown > limit.value) {
        shown = (int)limit.value;
    }
    fprintf(out, "OK LEADERBOARD metric=%s count=%d\n", metric, shown);
    for (int index = 0; index < shown; index += 1) {
        const Track *track = &candidates[index];
        int64_t value = 0;
        if (strcmp(metric, "score") == 0) {
            value = dom_score(track);
        } else if (strcmp(metric, "confidence") == 0) {
            value = track->confidence;
        } else {
            value = track->offset < 0 ? -track->offset : track->offset;
        }
        fprintf(out, "%d id=%s value=%" PRId64 " score=%" PRId64 "\n",
                index + 1, track->id, value, dom_score(track));
    }
    free(candidates);
    return res_ok();
}
