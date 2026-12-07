#include "common.h"

static const char *srch_metrics[] = {
    "words", "unique", "avg_len", "lexical", "sentiment", "rhyme", "repetition",
    "lines"
};

const char *srch_build_filters(const PairBag *bag, Filters *filters) {
    const char *value;
    int64_t floor = 0;
    memset(filters, 0, sizeof *filters);
    value = lex_pair_get(bag, "genre");
    if (value != NULL) {
        lex_trim_copy(filters->genre, sizeof filters->genre, value);
        lex_lower(filters->genre);
        if (!dom_valid_genre(filters->genre)) {
            return "BAD_GENRE";
        }
        filters->has_genre = 1;
    }
    value = lex_pair_get(bag, "status");
    if (value != NULL) {
        lex_trim_copy(filters->status, sizeof filters->status, value);
        lex_upper(filters->status);
        if (!dom_valid_status(filters->status)) {
            return "BAD_STATUS";
        }
        filters->has_status = 1;
    }
    value = lex_pair_get(bag, "min_bpm");
    if (value != NULL) {
        if (lex_parse_int(value, &floor) != ST_OK) {
            return "BAD_BPM";
        }
        filters->has_min_bpm = 1;
        filters->min_bpm = floor;
    }
    return NULL;
}

bool srch_matches(const Song *song, const Filters *filters) {
    if (filters->has_genre && strcmp(song->genre, filters->genre) != 0) {
        return false;
    }
    if (filters->has_status && strcmp(song->status, filters->status) != 0) {
        return false;
    }
    if (filters->has_min_bpm && (int64_t)song->bpm < filters->min_bpm) {
        return false;
    }
    return true;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static bool srch_metric_known(const char *metric) {
    size_t i;
    for (i = 0; i < sizeof srch_metrics / sizeof srch_metrics[0]; i++) {
        if (strcmp(metric, srch_metrics[i]) == 0) {
            return true;
        }
    }
    return false;
}

void srch_leaderboard(const Registry *repo, const PairBag *bag, Result *out) {
    const char *metric_text = lex_pair_get(bag, "metric");
    const char *top_text = lex_pair_get(bag, "top");
    char metric[32];
    int64_t top = 0;
    Filters filters;
    const char *error;
    RankRow *rows;
    size_t i;
    size_t count = 0;
    size_t limit;

    if (metric_text == NULL || top_text == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    lex_trim_copy(metric, sizeof metric, metric_text);
    lex_lower(metric);
    if (!srch_metric_known(metric)) {
        res_add(out, "ERR BAD_METRIC");
        return;
    }
    if (lex_parse_int(top_text, &top) != ST_OK) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    if (top < 1 || top > 50) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    error = srch_build_filters(bag, &filters);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    rows = (RankRow *)malloc((repo->count + 1) * sizeof(RankRow));
    if (rows == NULL) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    for (i = 0; i < repo->count; i++) {
        if (!srch_matches(&repo->songs[i], &filters)) {
            continue;
        }
        rows[count].value = met_metric_value(&repo->songs[i], metric);
        strcpy(rows[count].id, repo->songs[i].id);
        count++;
    }
    qsort(rows, count, sizeof(RankRow), srch_compare);
    limit = (size_t)top < count ? (size_t)top : count;
    res_add(out, "LEADERBOARD metric=%s count=%zu", metric, limit);
    for (i = 0; i < limit; i++) {
        res_add(out, "RANK %zu id=%s value=%" PRId64, i + 1, rows[i].id,
                rows[i].value);
    }
    free(rows);
}
