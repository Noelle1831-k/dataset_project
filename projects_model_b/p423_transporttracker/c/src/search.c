#include "common.h"

static const char *SRCH_FILTER_KEYS[5] = {
    "mode", "status", "route", "min_score", "max_score"
};

static int srch_mode_ok(const char *mode) {
    return dom_mode_index(mode) >= 0;
}

static int srch_status_ok(const char *status) {
    return strcmp(status, "ACTIVE") == 0 || strcmp(status, "DELAYED") == 0 ||
           strcmp(status, "FULL") == 0 || strcmp(status, "IDLE") == 0;
}

StatusCode srch_parse_filter(char (*args)[LEX_TOKEN_MAX], int argc, Filter *filter) {
    char keys[FILTER_MAX_PAIRS][LEX_TOKEN_MAX];
    char vals[FILTER_MAX_PAIRS][LEX_TOKEN_MAX];
    int pairs = 0;
    int i;
    StatusCode st;
    memset(filter, 0, sizeof(*filter));
    st = lex_parse_pairs(args, argc, SRCH_FILTER_KEYS, 5, 1, FILTER_MAX_PAIRS,
                         keys, vals, &pairs);
    if (st != ST_OK) {
        return st;
    }
    for (i = 0; i < pairs; i++) {
        const char *key = keys[i];
        const char *val = vals[i];
        if (strcmp(key, "mode") == 0) {
            if (!srch_mode_ok(val)) {
                return ST_BAD_ARG;
            }
            dom_copy(filter->mode, MODE_MAX, val);
        } else if (strcmp(key, "status") == 0) {
            if (!srch_status_ok(val)) {
                return ST_BAD_ARG;
            }
            dom_copy(filter->status, 8, val);
        } else if (strcmp(key, "route") == 0) {
            st = lex_parse_word(val, 1, 16, filter->route, ROUTE_MAX);
            if (st != ST_OK) {
                return st;
            }
        } else {
            int64_t bound = 0;
            st = lex_parse_int(val, 0, SCORE_BASE, &bound);
            if (st != ST_OK) {
                return st;
            }
            if (strcmp(key, "min_score") == 0) {
                filter->has_min = 1;
                filter->min_score = bound;
            } else {
                filter->has_max = 1;
                filter->max_score = bound;
            }
        }
    }
    return ST_OK;
}

int srch_matches(const Vehicle *vehicle, const Filter *filter) {
    int64_t score = dom_score_of(vehicle);
    if (filter->mode[0] != '\0' && strcmp(vehicle->mode, filter->mode) != 0) {
        return 0;
    }
    if (filter->route[0] != '\0' && strcmp(vehicle->route, filter->route) != 0) {
        return 0;
    }
    if (filter->has_min && score < filter->min_score) {
        return 0;
    }
    if (filter->has_max && score > filter->max_score) {
        return 0;
    }
    if (filter->status[0] != '\0' && strcmp(dom_status_of(vehicle), filter->status) != 0) {
        return 0;
    }
    return 1;
}

StatusCode srch_render_filter(const Registry *reg, char (*args)[LEX_TOKEN_MAX],
                              int argc, Out *out) {
    Filter filter;
    const Vehicle *ordered[MAX_VEHICLES];
    int n;
    int i;
    int hits = 0;
    StatusCode st = srch_parse_filter(args, argc, &filter);
    if (st != ST_OK) {
        return st;
    }
    n = reg_sorted(reg, ordered, MAX_VEHICLES);
    met_out_init(out);
    for (i = 0; i < n; i++) {
        if (srch_matches(ordered[i], &filter)) {
            hits++;
        }
    }
    met_add(out, "MATCH %d", hits);
    for (i = 0; i < n; i++) {
        const Vehicle *v = ordered[i];
        if (srch_matches(v, &filter)) {
            met_add(out, "%s %s %s %s %" PRId64, v->vid, v->mode, v->route,
                    dom_status_of(v), dom_score_of(v));
        }
    }
    return ST_OK;
}

static int srch_rank_cmp(const void *left, const void *right) {
    const Vehicle *const *a = (const Vehicle *const *)left;
    const Vehicle *const *b = (const Vehicle *const *)right;
    int64_t sa = dom_score_of(a[0]);
    int64_t sb = dom_score_of(b[0]);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (a[0]->delay_sec != b[0]->delay_sec) {
        return a[0]->delay_sec < b[0]->delay_sec ? -1 : 1;
    }
    return strcmp(a[0]->vid, b[0]->vid);
}

StatusCode srch_render_leaderboard(const Registry *reg, char (*args)[LEX_TOKEN_MAX],
                                   int argc, Out *out) {
    int64_t limit = 0;
    const Vehicle *ordered[MAX_VEHICLES];
    int n;
    int i;
    StatusCode st;
    if (argc != 1) {
        return ST_SYNTAX;
    }
    st = lex_parse_int(args[0], RANK_MIN, RANK_MAX, &limit);
    if (st != ST_OK) {
        return st;
    }
    n = reg_sorted(reg, ordered, MAX_VEHICLES);
    if (n == 0) {
        return ST_EMPTY;
    }
    qsort(ordered, (size_t)n, sizeof(ordered[0]), srch_rank_cmp);
    met_out_init(out);
    for (i = 0; i < n && (int64_t)i < limit; i++) {
        const Vehicle *v = ordered[i];
        met_add(out, "RANK %d %s %s %" PRId64, i + 1, v->vid, v->mode,
                dom_score_of(v));
    }
    return ST_OK;
}
