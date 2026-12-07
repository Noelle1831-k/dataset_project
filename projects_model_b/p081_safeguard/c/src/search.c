#include "common.h"

static bool push_row(DeviceVec *vec, const Device *device) {
    if (vec->len == vec->cap) {
        size_t next = vec->cap == 0 ? 8 : vec->cap * 2;
        Device *grown = (Device *)realloc(vec->items, next * sizeof(Device));
        if (grown == NULL) {
            return false;
        }
        vec->items = grown;
        vec->cap = next;
    }
    vec->items[vec->len] = *device;
    vec->len += 1;
    return true;
}

static bool row_matches(const Device *device, const RankQuery *query) {
    if (query->has_type && strcmp(device->dev_type, query->type) != 0) {
        return false;
    }
    if (query->has_min && device->posture < query->min_posture) {
        return false;
    }
    if (query->has_max && device->risk > query->max_risk) {
        return false;
    }
    return true;
}

static int cmp_rows(const void *left, const void *right) {
    const Device *a = (const Device *)left;
    const Device *b = (const Device *)right;
    if (a->risk != b->risk) {
        return a->risk > b->risk ? -1 : 1;
    }
    if (a->threats != b->threats) {
        return a->threats > b->threats ? -1 : 1;
    }
    return strcmp(a->dev_id, b->dev_id);
}

StatusCode srch_parse_bounds(const Fields *fields, RankQuery *query) {
    int64_t value = 0;
    StatusCode code;
    query->has_type = 0;
    query->has_min = 0;
    query->has_max = 0;
    query->k = 5;
    if (lex_field(fields, "type") != NULL) {
        const char *type = lex_field(fields, "type");
        if (!dom_is_type(type)) {
            return ST_BAD_ARG;
        }
        query->has_type = 1;
        memcpy(query->type, type, strlen(type) + 1);
    }
    if (lex_field(fields, "minposture") != NULL) {
        code = lex_decode_int(lex_field(fields, "minposture"), &value);
        if (code != ST_OK) {
            return code;
        }
        if (value > 100) {
            return ST_RANGE;
        }
        query->has_min = 1;
        query->min_posture = value;
    }
    if (lex_field(fields, "maxrisk") != NULL) {
        code = lex_decode_int(lex_field(fields, "maxrisk"), &value);
        if (code != ST_OK) {
            return code;
        }
        if (value > 10000) {
            return ST_RANGE;
        }
        query->has_max = 1;
        query->max_risk = value;
    }
    if (lex_field(fields, "k") != NULL) {
        code = lex_decode_int(lex_field(fields, "k"), &value);
        if (code != ST_OK) {
            return code;
        }
        if (value < 1 || value > 50) {
            return ST_RANGE;
        }
        query->k = value;
    }
    return ST_OK;
}

void srch_rank(const DeviceVec *all, const RankQuery *query, DeviceVec *rows, int64_t *total) {
    DeviceVec matched;
    size_t index = 0;
    int64_t take = 0;
    matched.items = NULL;
    matched.len = 0;
    matched.cap = 0;
    for (index = 0; index < all->len; index += 1) {
        if (row_matches(&all->items[index], query)) {
            push_row(&matched, &all->items[index]);
        }
    }
    if (matched.len > 1) {
        qsort(matched.items, matched.len, sizeof(Device), cmp_rows);
    }
    *total = (int64_t)matched.len;
    for (take = 0; take < query->k && (size_t)take < matched.len; take += 1) {
        push_row(rows, &matched.items[take]);
    }
    vec_free(&matched);
}

void srch_render(const DeviceVec *rows, int64_t total) {
    size_t index = 0;
    if (rows->len == 0) {
        printf("RANK EMPTY\n");
        return;
    }
    for (index = 0; index < rows->len; index += 1) {
        const Device *device = &rows->items[index];
        printf("RANK %" PRId64 " id=%s risk=%" PRId64 " threats=%" PRId64 " posture=%" PRId64 "\n",
               (int64_t)(index + 1), device->dev_id, device->risk, device->threats,
               device->posture);
    }
    printf("RANK TOTAL %" PRId64 "\n", total);
}
