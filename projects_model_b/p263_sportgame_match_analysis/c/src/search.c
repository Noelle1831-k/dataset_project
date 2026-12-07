#include "common.h"

static const char *const SORT_FIELDS[] = {
    "score", "goals", "assists", "minutes", "id", "sport"
};

static bool text_sort(SortKey key) {
    return key == SORT_ID || key == SORT_SPORT;
}

static bool parse_sort(const char *name, SortKey *out) {
    for (int i = 0; i < 6; i++) {
        if (strcmp(name, SORT_FIELDS[i]) == 0) {
            *out = (SortKey)i;
            return true;
        }
    }
    return false;
}

static bool parse_status(const char *name, StatusFilter *out) {
    if (strcmp(name, "all") == 0) {
        *out = FILTER_ALL;
        return true;
    }
    if (strcmp(name, "pending") == 0) {
        *out = FILTER_PENDING;
        return true;
    }
    if (strcmp(name, "recorded") == 0) {
        *out = FILTER_RECORDED;
        return true;
    }
    return false;
}

static bool read_bound(const Pairs *pairs, const char *key, int64_t ceiling,
                       bool *present, int64_t *value, const char **error) {
    const char *raw = lex_pair(pairs, key);
    if (raw == NULL) {
        return true;
    }
    int64_t decoded = 0;
    if (!lex_decode_int(raw, &decoded)) {
        *error = "BAD_INT";
        return false;
    }
    if (decoded < 0 || decoded > ceiling) {
        *error = "RANGE";
        return false;
    }
    *present = true;
    *value = decoded;
    return true;
}

bool srch_parse_query(const Pairs *pairs, Query *query, const char **error) {
    static const char *const KEYS[] = {
        "sport", "status", "min_goals", "max_goals", "min_score",
        "max_score", "sort", "order", "limit"
    };
    memset(query, 0, sizeof(Query));
    query->status = FILTER_ALL;
    query->sort = SORT_SCORE;
    query->order = ORDER_DESC;
    query->limit = 20;
    *error = lex_reject_unknown(pairs, KEYS, 9);
    if (*error != NULL) {
        return false;
    }
    const char *raw = lex_pair(pairs, "status");
    if (raw != NULL) {
        char status[MAX_TOKEN_LEN + 1];
        lex_normalize_word(raw, status, sizeof(status));
        if (!parse_status(status, &query->status)) {
            *error = "BAD_ARG";
            return false;
        }
    }
    raw = lex_pair(pairs, "sport");
    if (raw != NULL) {
        lex_normalize_word(raw, query->sport, sizeof(query->sport));
        if (!lex_valid_word(query->sport)) {
            *error = "BAD_ARG";
            return false;
        }
        query->has_sport = true;
    }
    raw = lex_pair(pairs, "sort");
    if (raw != NULL) {
        char sort_name[MAX_TOKEN_LEN + 1];
        lex_normalize_word(raw, sort_name, sizeof(sort_name));
        if (!parse_sort(sort_name, &query->sort)) {
            *error = "BAD_ARG";
            return false;
        }
    }
    raw = lex_pair(pairs, "order");
    if (raw != NULL) {
        char order[MAX_TOKEN_LEN + 1];
        lex_normalize_word(raw, order, sizeof(order));
        if (strcmp(order, "asc") == 0) {
            query->order = ORDER_ASC;
        } else if (strcmp(order, "desc") == 0) {
            query->order = ORDER_DESC;
        } else {
            *error = "BAD_ARG";
            return false;
        }
    }
    bool limit_seen = false;
    if (!read_bound(pairs, "min_goals", 99999, &query->has_min_goals,
                    &query->min_goals, error) ||
        !read_bound(pairs, "max_goals", 99999, &query->has_max_goals,
                    &query->max_goals, error) ||
        !read_bound(pairs, "min_score", 99999, &query->has_min_score,
                    &query->min_score, error) ||
        !read_bound(pairs, "max_score", 99999, &query->has_max_score,
                    &query->max_score, error) ||
        !read_bound(pairs, "limit", 100, &limit_seen, &query->limit, error)) {
        return false;
    }
    (void)limit_seen;
    if (query->has_min_goals && query->has_max_goals &&
        query->min_goals > query->max_goals) {
        *error = "RANGE";
        return false;
    }
    if (query->has_min_score && query->has_max_score &&
        query->min_score > query->max_score) {
        *error = "RANGE";
        return false;
    }
    return true;
}

bool srch_matches(const Match *match, const Query *query) {
    if (query->status != FILTER_ALL) {
        bool recorded = query->status == FILTER_RECORDED;
        if (match->recorded != recorded) {
            return false;
        }
    }
    if (query->has_sport && strcmp(match->sport, query->sport) != 0) {
        return false;
    }
    bool needs_metrics = query->has_min_goals || query->has_max_goals ||
                         query->has_min_score || query->has_max_score;
    if (!match->recorded) {
        return !needs_metrics;
    }
    int64_t score = dom_score(match);
    if (query->has_min_goals && match->goals < query->min_goals) {
        return false;
    }
    if (query->has_max_goals && match->goals > query->max_goals) {
        return false;
    }
    if (query->has_min_score && score < query->min_score) {
        return false;
    }
    if (query->has_max_score && score > query->max_score) {
        return false;
    }
    return true;
}

static int compare_text(const Match *left, const Match *right, SortKey key,
                        SortOrder order) {
    const char *a = key == SORT_ID ? left->id : left->sport;
    const char *b = key == SORT_ID ? right->id : right->sport;
    int cmp = strcmp(a, b);
    if (cmp == 0) {
        return 0;
    }
    if (order == ORDER_ASC) {
        return cmp < 0 ? -1 : 1;
    }
    return cmp > 0 ? -1 : 1;
}

static FieldId sort_field(SortKey key) {
    if (key == SORT_GOALS) {
        return FIELD_GOALS;
    }
    if (key == SORT_ASSISTS) {
        return FIELD_ASSISTS;
    }
    return FIELD_MINUTES;
}

int srch_compare(const Match *left, const Match *right, const Query *query) {
    if (text_sort(query->sort)) {
        int text = compare_text(left, right, query->sort, query->order);
        if (text != 0) {
            return text;
        }
    } else {
        int64_t a = query->sort == SORT_SCORE
                        ? (left->recorded ? dom_score(left) : -1)
                        : dom_field_value(left, sort_field(query->sort));
        int64_t b = query->sort == SORT_SCORE
                        ? (right->recorded ? dom_score(right) : -1)
                        : dom_field_value(right, sort_field(query->sort));
        if (a != b) {
            if (query->order == ORDER_ASC) {
                return a < b ? -1 : 1;
            }
            return a > b ? -1 : 1;
        }
    }
    int64_t left_score = left->recorded ? dom_score(left) : -1;
    int64_t right_score = right->recorded ? dom_score(right) : -1;
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    int by_id = strcmp(left->id, right->id);
    return by_id < 0 ? -1 : (by_id > 0 ? 1 : 0);
}

void srch_render_row(const Match *match, char *out, size_t cap) {
    char goals[24];
    char assists[24];
    char minutes[24];
    char score[24];
    dom_render_metric(match, FIELD_GOALS, goals, sizeof(goals));
    dom_render_metric(match, FIELD_ASSISTS, assists, sizeof(assists));
    dom_render_metric(match, FIELD_MINUTES, minutes, sizeof(minutes));
    dom_render_score(match, score, sizeof(score));
    snprintf(out, cap, "MATCH %s sport=%s status=%s goals=%s assists=%s"
             " minutes=%s score=%s", match->id, match->sport, dom_status(match),
             goals, assists, minutes, score);
}

void srch_run(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs) {
    (void)jrn;
    Query query;
    const char *error = NULL;
    if (!srch_parse_query(pairs, &query, &error)) {
        res_error(out, error);
        return;
    }
    Match rows[MAX_MATCHES];
    int count = 0;
    for (size_t i = 0; i < reg->count; i++) {
        if (srch_matches(&reg->items[i], &query)) {
            rows[count++] = reg->items[i];
        }
    }
    for (int i = 1; i < count; i++) {
        Match current = rows[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(&rows[j], &current, &query) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = current;
    }
    int visible = count;
    if (query.limit > 0 && visible > (int)query.limit) {
        visible = (int)query.limit;
    }
    res_line(out, "OK FILTER count=%d", visible);
    char row[MAX_RESULT_LEN];
    for (int i = 0; i < visible; i++) {
        srch_render_row(&rows[i], row, sizeof(row));
        res_line(out, "%s", row);
    }
}
