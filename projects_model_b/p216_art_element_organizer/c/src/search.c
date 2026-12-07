#include "common.h"

static const char *const FILTER_FIELDS[] = {"kind", "tag", "min", "max"};

static int cmp_id(const void *left, const void *right) {
    const Element *a = (const Element *)left;
    const Element *b = (const Element *)right;
    return strcmp(a->id, b->id);
}

static int cmp_rank(const void *left, const void *right) {
    const Element *a = (const Element *)left;
    const Element *b = (const Element *)right;
    if (a->weight != b->weight) return a->weight > b->weight ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_parse_filter(char tokens[][TOKEN_LEN], int ntok, Filter *filter,
                             const char **error) {
    Fields fields;
    if (lex_parse_fields(tokens, ntok, 1, FILTER_FIELDS, 4,
                         &fields, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < fields.count; index++) {
        const char *key = fields.items[index].key;
        const char *value = fields.items[index].value;
        if (strcmp(key, "kind") == 0) {
            if (!dom_is_kind(value)) {
                *error = "ERR ARG";
                return ST_BAD_ARG;
            }
            filter->has_kind = true;
            snprintf(filter->kind, sizeof(filter->kind), "%s", value);
        } else if (strcmp(key, "tag") == 0) {
            if (!lex_valid_text(value, 20)) {
                *error = "ERR ARG";
                return ST_BAD_ARG;
            }
            filter->has_tag = true;
            snprintf(filter->tag, sizeof(filter->tag), "%s", value);
        } else if (strcmp(key, "min") == 0 || strcmp(key, "max") == 0) {
            int64_t parsed = 0;
            if (lex_parse_int(value, 0, 1000, &parsed, error) != ST_OK) {
                return ST_BAD_ARG;
            }
            if (strcmp(key, "min") == 0) {
                filter->has_min = true;
                filter->min_weight = (int)parsed;
            } else {
                filter->has_max = true;
                filter->max_weight = (int)parsed;
            }
        }
    }
    if (filter->has_min && filter->has_max
        && filter->min_weight > filter->max_weight) {
        *error = "ERR RANGE";
        return ST_BAD_ARG;
    }
    return ST_OK;
}

size_t srch_filter(const Element *items, size_t n, const Filter *filter,
                   Element *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < n && count < cap; index++) {
        const Element *item = &items[index];
        if (filter->has_kind && strcmp(item->kind, filter->kind) != 0) continue;
        if (filter->has_tag && strcmp(item->tag, filter->tag) != 0) continue;
        if (filter->has_min && item->weight < filter->min_weight) continue;
        if (filter->has_max && item->weight > filter->max_weight) continue;
        out[count++] = *item;
    }
    if (count > 1) qsort(out, count, sizeof(Element), cmp_id);
    return count;
}

size_t srch_ranked(const Element *items, size_t n, int64_t limit,
                   Element *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < n && count < cap; index++) {
        out[count++] = items[index];
    }
    if (count > 1) qsort(out, count, sizeof(Element), cmp_rank);
    if (limit <= 0) return 0;
    if ((size_t)limit < count) return (size_t)limit;
    return count;
}
