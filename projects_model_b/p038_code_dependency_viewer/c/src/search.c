#include "common.h"

#define SRCH_CAP 600
#define SRCH_USAGE "IMPACT id [depth=...]"

typedef struct {
    int distance;
    char ident[DOM_ID_MAX + 1];
} Hit;

static int srch_seen(const char seen[][DOM_ID_MAX + 1], int count,
                     const char *ident) {
    for (int index = 0; index < count; index++) {
        if (strcmp(seen[index], ident) == 0) {
            return 1;
        }
    }
    return 0;
}

static int cmp_hit(const void *left, const void *right) {
    const Hit *first = (const Hit *)left;
    const Hit *second = (const Hit *)right;
    if (first->distance != second->distance) {
        return first->distance - second->distance;
    }
    return strcmp(first->ident, second->ident);
}

int srch_impact(const Registry *reg, const TokenVec *tokens, CliError *err) {
    int arg_count = tokens->count - 1;
    if (arg_count != 1 && arg_count != 2) {
        lex_fail(err, "ARGS", SRCH_USAGE);
        return 0;
    }
    char ident[DOM_ID_MAX + 1];
    if (!lex_parse_ident(tokens->items[1], ident, err)) {
        return 0;
    }
    if (reg_find(reg, ident) < 0) {
        lex_fail(err, "NOT_FOUND", ident);
        return 0;
    }
    int depth = 3;
    if (arg_count == 2) {
        LexOptions options;
        const char *allowed[] = {"depth"};
        if (!lex_parse_options(tokens, 2, allowed, 1, &options, err)) {
            return 0;
        }
        const char *value = lex_option_value(&options, "depth");
        if (!lex_parse_unsigned(value, 0, 10, "depth", &depth, err)) {
            return 0;
        }
    }
    char seen[SRCH_CAP][DOM_ID_MAX + 1];
    char frontier[SRCH_CAP][DOM_ID_MAX + 1];
    char following[SRCH_CAP][DOM_ID_MAX + 1];
    char direct[SRCH_CAP][DOM_ID_MAX + 1];
    Hit hits[SRCH_CAP];
    int seen_count = 1;
    snprintf(seen[0], sizeof(seen[0]), "%s", ident);
    int hit_count = 0;
    int frontier_count = 0;
    reg_direct_list(reg, ident, frontier, SRCH_CAP, &frontier_count);
    for (int index = 0; index < frontier_count; index++) {
        snprintf(seen[seen_count++], sizeof(seen[0]), "%s", frontier[index]);
        snprintf(hits[hit_count].ident, sizeof(hits[hit_count].ident), "%s",
                 frontier[index]);
        hits[hit_count].distance = 1;
        hit_count++;
    }
    int distance = 1;
    while (frontier_count > 0 && distance < depth) {
        int next_count = 0;
        for (int current = 0; current < frontier_count; current++) {
            int direct_count = 0;
            reg_direct_list(reg, frontier[current], direct, SRCH_CAP,
                            &direct_count);
            for (int index = 0; index < direct_count; index++) {
                if (srch_seen(seen, seen_count, direct[index])) {
                    continue;
                }
                snprintf(seen[seen_count++], sizeof(seen[0]), "%s",
                         direct[index]);
                snprintf(hits[hit_count].ident, sizeof(hits[hit_count].ident),
                         "%s", direct[index]);
                hits[hit_count].distance = distance + 1;
                hit_count++;
                snprintf(following[next_count++], sizeof(following[0]), "%s",
                         direct[index]);
            }
        }
        memcpy(frontier, following,
               (size_t)next_count * sizeof(frontier[0]));
        frontier_count = next_count;
        distance++;
    }
    qsort(hits, (size_t)hit_count, sizeof(Hit), cmp_hit);
    int selected = 0;
    for (int index = 0; index < hit_count; index++) {
        if (hits[index].distance <= depth) {
            selected++;
        }
    }
    printf("OK IMPACT id=%s depth=%d count=%d\n", ident, depth, selected);
    for (int index = 0; index < hit_count; index++) {
        if (hits[index].distance > depth) {
            continue;
        }
        int node_index = reg_find(reg, hits[index].ident);
        const DomNode *node = reg_node_at(reg, node_index);
        printf("HIT %d id=%s complexity=%d\n", hits[index].distance,
               node->ident, node->complexity);
    }
    return 1;
}

static const Registry *filter_reg;
static const char *filter_order;

static int cmp_filter_node(const void *left, const void *right) {
    const DomNode *first = (const DomNode *)left;
    const DomNode *second = (const DomNode *)right;
    if (strcmp(filter_order, "complexity") == 0 &&
        first->complexity != second->complexity) {
        return second->complexity - first->complexity;
    }
    if (strcmp(filter_order, "deps") == 0 &&
        first->dep_count != second->dep_count) {
        return second->dep_count - first->dep_count;
    }
    if (strcmp(filter_order, "fanout") == 0) {
        int first_count = reg_direct_count(filter_reg, first->ident);
        int second_count = reg_direct_count(filter_reg, second->ident);
        if (first_count != second_count) {
            return second_count - first_count;
        }
    }
    return strcmp(first->ident, second->ident);
}

int srch_filter(const Registry *reg, const TokenVec *tokens, CliError *err) {
    LexOptions options;
    const char *allowed[] = {"kind", "min", "max", "sort", "limit"};
    if (!lex_parse_options(tokens, 1, allowed, 5, &options, err)) {
        return 0;
    }
    const char *kind = lex_option_value(&options, "kind");
    const char *parsed_kind = NULL;
    if (kind != NULL) {
        parsed_kind = dom_parse_kind(kind, err);
        if (parsed_kind == NULL) {
            return 0;
        }
    }
    int low = 0;
    int high = 1000;
    int limit = -1;
    const char *value = lex_option_value(&options, "min");
    if (value != NULL &&
        !lex_parse_unsigned(value, 0, 1000, "min", &low, err)) {
        return 0;
    }
    value = lex_option_value(&options, "max");
    if (value != NULL &&
        !lex_parse_unsigned(value, 0, 1000, "max", &high, err)) {
        return 0;
    }
    if (low > high) {
        lex_fail(err, "RANGE", "min>max");
        return 0;
    }
    const char *order = lex_option_value(&options, "sort");
    if (order == NULL) {
        order = "id";
    }
    if (strcmp(order, "id") != 0 && strcmp(order, "complexity") != 0 &&
        strcmp(order, "deps") != 0 && strcmp(order, "fanout") != 0) {
        char detail[LEX_DETAIL_CAP];
        snprintf(detail, sizeof(detail), "sort=%s", order);
        lex_fail(err, "ARGS", detail);
        return 0;
    }
    value = lex_option_value(&options, "limit");
    if (value != NULL &&
        !lex_parse_unsigned(value, 0, 1000, "limit", &limit, err)) {
        return 0;
    }
    int capacity = reg->count;
    DomNode *matched = NULL;
    int *values = NULL;
    if (capacity > 0) {
        matched = (DomNode *)malloc((size_t)capacity * sizeof(DomNode));
        values = (int *)malloc((size_t)capacity * sizeof(int));
        if (matched == NULL || values == NULL) {
            free(matched);
            free(values);
            lex_fail(err, "ARGS", "memory");
            return 0;
        }
    }
    int total = 0;
    for (int index = 0; index < reg->count; index++) {
        const DomNode *node = reg_node_at(reg, index);
        if (parsed_kind != NULL && strcmp(node->kind, parsed_kind) != 0) {
            continue;
        }
        if (node->complexity < low || node->complexity > high) {
            continue;
        }
        matched[total] = *node;
        values[total] = node->complexity;
        total++;
    }
    filter_reg = reg;
    filter_order = order;
    if (total > 1) {
        qsort(matched, (size_t)total, sizeof(DomNode), cmp_filter_node);
    }
    int shown = limit >= 0 && limit < total ? limit : total;
    char summary[256];
    met_summary(total, shown, values, total, summary, sizeof(summary));
    printf("%s\n", summary);
    for (int index = 0; index < shown; index++) {
        char line[256];
        int impact = reg_direct_count(reg, matched[index].ident);
        dom_node_line(&matched[index], impact, line, sizeof(line));
        printf("%s\n", line);
    }
    free(matched);
    free(values);
    return 1;
}
