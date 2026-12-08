#include "common.h"

static int srch_matches(const Node *node, const FilterQuery *query) {
    if (query->has_zone && strcmp(node->zone, query->zone) != 0) {
        return 0;
    }
    if (query->has_kind && strcmp(node->kind, query->kind) != 0) {
        return 0;
    }
    if (query->has_state && strcmp(node->state, query->state) != 0) {
        return 0;
    }
    return node->risk >= query->min_risk && node->risk <= query->max_risk;
}

static StatusCode srch_filter(const PairList *pairs, FilterQuery *query) {
    const char *allowed[] = {"zone", "kind", "state", "minrisk", "maxrisk",
                             "sort", "order", "limit"};
    StatusCode status = lex_require(pairs, allowed, 8, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    memset(query, 0, sizeof(*query));
    strcpy(query->sort, "id");
    strcpy(query->order, "asc");
    query->max_risk = 1000;
    const char *value = lex_find(pairs, "zone");
    if (value != NULL) {
        if (!dom_valid_token(value, 16)) {
            return ST_BAD_VALUE;
        }
        query->has_zone = 1;
        strcpy(query->zone, value);
    }
    value = lex_find(pairs, "kind");
    if (value != NULL) {
        if (strlen(value) >= sizeof(query->kind)) {
            return ST_BAD_VALUE;
        }
        strcpy(query->kind, value);
        for (size_t index = 0; query->kind[index] != '\0'; index += 1) {
            query->kind[index] = (char)toupper((unsigned char)query->kind[index]);
        }
        if (strcmp(query->kind, "EDGE") != 0 && strcmp(query->kind, "CORE") != 0 &&
            strcmp(query->kind, "DB") != 0 && strcmp(query->kind, "IOT") != 0 &&
            strcmp(query->kind, "USER") != 0) {
            return ST_BAD_VALUE;
        }
        query->has_kind = 1;
    }
    value = lex_find(pairs, "state");
    if (value != NULL) {
        status = dom_parse_state(value, query->state);
        if (status != ST_OK) {
            return status;
        }
        query->has_state = 1;
    }
    value = lex_find(pairs, "minrisk");
    if (value != NULL) {
        status = lex_int(value, &query->min_risk, 0, 1000);
        if (status != ST_OK) {
            return status;
        }
        query->has_min = 1;
    }
    value = lex_find(pairs, "maxrisk");
    if (value != NULL) {
        status = lex_int(value, &query->max_risk, 0, 1000);
        if (status != ST_OK) {
            return status;
        }
        query->has_max = 1;
    }
    if (query->min_risk > query->max_risk) {
        return ST_BAD_VALUE;
    }
    value = lex_find(pairs, "sort");
    if (value != NULL) {
        if (strcmp(value, "id") != 0 && strcmp(value, "risk") != 0 &&
            strcmp(value, "zone") != 0) {
            return ST_BAD_VALUE;
        }
        strcpy(query->sort, value);
    }
    value = lex_find(pairs, "order");
    if (value != NULL) {
        if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
            return ST_BAD_VALUE;
        }
        strcpy(query->order, value);
    }
    value = lex_find(pairs, "limit");
    if (value != NULL) {
        status = lex_int(value, &query->limit, 0, 1000);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

static int srch_compare(const Node *left, const Node *right, const FilterQuery *query) {
    int64_t numeric_left = 0;
    int64_t numeric_right = 0;
    int text_result = 0;
    int numeric = strcmp(query->sort, "risk") == 0;
    if (numeric) {
        numeric_left = left->risk;
        numeric_right = right->risk;
    } else {
        const char *a = strcmp(query->sort, "zone") == 0 ? left->zone : left->id;
        const char *b = strcmp(query->sort, "zone") == 0 ? right->zone : right->id;
        text_result = strcmp(a, b);
    }
    int result = numeric ? (numeric_left < numeric_right ? -1 : numeric_left > numeric_right) :
        (text_result < 0 ? -1 : text_result > 0);
    if (result != 0) {
        return strcmp(query->order, "asc") == 0 ? result : -result;
    }
    int ids = strcmp(left->id, right->id);
    return ids < 0 ? -1 : ids > 0;
}

static void srch_sort(Node *nodes, int count, const FilterQuery *query) {
    for (int index = 1; index < count; index += 1) {
        Node value = nodes[index];
        int move = index;
        while (move > 0 && srch_compare(&nodes[move - 1], &value, query) > 0) {
            nodes[move] = nodes[move - 1];
            move -= 1;
        }
        nodes[move] = value;
    }
}

StatusCode srch_run(const Registry *registry, const PairList *pairs) {
    FilterQuery query;
    StatusCode status = srch_filter(pairs, &query);
    if (status != ST_OK) {
        return status;
    }
    Node found[MAX_NODES];
    int count = 0;
    for (int index = 0; index < registry->count; index += 1) {
        if (srch_matches(&registry->nodes[index], &query)) {
            found[count] = registry->nodes[index];
            count += 1;
        }
    }
    srch_sort(found, count, &query);
    int shown = query.limit == 0 || query.limit > count ? count : (int)query.limit;
    printf("FILTER matched=%d shown=%d\n", count, shown);
    char buffer[256];
    for (int index = 0; index < shown; index += 1) {
        met_format_node(&found[index], -1, buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    return ST_OK;
}
