#include "common.h"

static void srch_lower(char *text) {
    for (; *text != '\0'; text++) {
        *text = (char)tolower((unsigned char)*text);
    }
}

const char *srch_parse_filter(const LexPairs *pairs, FilterQuery *query) {
    static const char *const optional[] = {"proto", "min_score", "max_score", "sort", "order", "limit"};
    const char *error = lex_require(pairs, NULL, 0, optional, 6);
    const char *value;
    memset(query, 0, sizeof *query);
    query->min_score = 0;
    query->max_score = 10000;
    strcpy(query->sort_key, "score");
    strcpy(query->order, "desc");
    if (error != NULL) {
        return error;
    }
    if ((value = lex_get(pairs, "proto")) != NULL) {
        query->has_proto = 1;
        if ((error = lex_validate_proto(value, query->proto)) != NULL) {
            return error;
        }
    }
    if ((value = lex_get(pairs, "min_score")) != NULL) {
        if ((error = lex_parse_int(value, 0, 10000, &query->min_score)) != NULL) {
            return error;
        }
    }
    if ((value = lex_get(pairs, "max_score")) != NULL) {
        if ((error = lex_parse_int(value, 0, 10000, &query->max_score)) != NULL) {
            return error;
        }
    }
    if ((value = lex_get(pairs, "sort")) != NULL) {
        if (strlen(value) >= sizeof query->sort_key) {
            return "BAD_ARG";
        }
        strcpy(query->sort_key, value);
        srch_lower(query->sort_key);
        if (strcmp(query->sort_key, "score") != 0 && strcmp(query->sort_key, "bytes") != 0 &&
            strcmp(query->sort_key, "id") != 0) {
            return "BAD_ARG";
        }
    }
    if ((value = lex_get(pairs, "order")) != NULL) {
        if (strlen(value) >= sizeof query->order) {
            return "BAD_ARG";
        }
        strcpy(query->order, value);
        srch_lower(query->order);
        if (strcmp(query->order, "asc") != 0 && strcmp(query->order, "desc") != 0) {
            return "BAD_ARG";
        }
    }
    if ((value = lex_get(pairs, "limit")) != NULL) {
        query->has_limit = 1;
        if ((error = lex_parse_int(value, 0, 100000, &query->limit)) != NULL) {
            return error;
        }
    }
    return NULL;
}

int srch_matches(const Flow *flow, const FilterQuery *query) {
    if (query->has_proto && strcmp(flow->proto, query->proto) != 0) {
        return 0;
    }
    return flow->score >= query->min_score && flow->score <= query->max_score;
}

int srch_compare(const Flow *left, const Flow *right, const char *sort_key, const char *order) {
    int primary = 0;
    if (strcmp(sort_key, "id") == 0) {
        primary = strcmp(left->id, right->id);
    } else if (strcmp(sort_key, "bytes") == 0) {
        primary = left->bytes < right->bytes ? -1 : (left->bytes > right->bytes ? 1 : 0);
    } else {
        primary = left->score < right->score ? -1 : (left->score > right->score ? 1 : 0);
    }
    if (strcmp(order, "desc") == 0) {
        primary = -primary;
    }
    if (primary != 0) {
        return primary < 0 ? -1 : 1;
    }
    int tie = strcmp(left->id, right->id);
    return tie < 0 ? -1 : (tie > 0 ? 1 : 0);
}

void srch_sort(Flow *flows, int count, const char *sort_key, const char *order) {
    for (int index = 1; index < count; index++) {
        Flow held = flows[index];
        int slot = index - 1;
        while (slot >= 0 && srch_compare(&held, &flows[slot], sort_key, order) < 0) {
            flows[slot + 1] = flows[slot];
            slot--;
        }
        flows[slot + 1] = held;
    }
}

Flow *srch_filter(const Flow *flows, int count, const FilterQuery *query, int *out_count) {
    *out_count = 0;
    if (count <= 0) {
        return NULL;
    }
    Flow *selected = (Flow *)malloc((size_t)count * sizeof(Flow));
    if (selected == NULL) {
        return NULL;
    }
    for (int index = 0; index < count; index++) {
        if (srch_matches(&flows[index], query)) {
            selected[(*out_count)++] = flows[index];
        }
    }
    srch_sort(selected, *out_count, query->sort_key, query->order);
    return selected;
}

static int srch_rank_compare(const Flow *left, const Flow *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->bytes != right->bytes) {
        return left->bytes > right->bytes ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

Flow *srch_leaderboard(const Flow *flows, int count, int64_t limit, int *out_count) {
    *out_count = 0;
    if (count <= 0) {
        return NULL;
    }
    int keep = count < (int)limit ? count : (int)limit;
    Flow *ranked = (Flow *)malloc((size_t)count * sizeof(Flow));
    if (ranked == NULL) {
        return NULL;
    }
    memcpy(ranked, flows, (size_t)count * sizeof(Flow));
    for (int index = 1; index < count; index++) {
        Flow held = ranked[index];
        int slot = index - 1;
        while (slot >= 0 && srch_rank_compare(&held, &ranked[slot]) < 0) {
            ranked[slot + 1] = ranked[slot];
            slot--;
        }
        ranked[slot + 1] = held;
    }
    *out_count = keep;
    return ranked;
}
