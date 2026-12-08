#include "common.h"

static const char *SORT_CHOICES[] = {"bytes", "files", "depth", "path", "id"};
static const char *ORDER_CHOICES[] = {"asc", "desc"};

static int entity_compare(const Entity *left, const Entity *right,
                          const char *sort_key, bool desc) {
    int cmp = 0;
    if (strcmp(sort_key, "bytes") == 0) {
        cmp = left->bytes < right->bytes ? -1 : (left->bytes > right->bytes ? 1 : 0);
    } else if (strcmp(sort_key, "files") == 0) {
        cmp = left->files < right->files ? -1 : (left->files > right->files ? 1 : 0);
    } else if (strcmp(sort_key, "depth") == 0) {
        cmp = left->depth < right->depth ? -1 : (left->depth > right->depth ? 1 : 0);
    } else if (strcmp(sort_key, "path") == 0) {
        cmp = strcmp(left->path, right->path);
    } else {
        cmp = strcmp(left->id, right->id);
    }
    if (cmp == 0) {
        return strcmp(left->id, right->id);
    }
    return desc ? -cmp : cmp;
}

void srch_order(Entity *rows, size_t n, const char *sort_key, const char *order) {
    bool desc = strcmp(order, "desc") == 0;
    size_t i;
    for (i = 1; i < n; ++i) {
        Entity key = rows[i];
        size_t j = i;
        while (j > 0 && entity_compare(&rows[j - 1], &key, sort_key, desc) > 0) {
            rows[j] = rows[j - 1];
            j -= 1;
        }
        rows[j] = key;
    }
}

bool srch_parse(const Args *args, Criteria *criteria, CliError *err) {
    const char *value;
    char buffer[16];
    memset(criteria, 0, sizeof *criteria);
    value = args_get(args, "tier");
    if (value != NULL) {
        criteria->has_tier = true;
        if (!lex_tier(value, criteria->tier, err)) {
            return false;
        }
    }
    value = args_get(args, "status");
    if (value != NULL) {
        criteria->has_status = true;
        if (!lex_status(value, criteria->status, err)) {
            return false;
        }
    }
    value = args_get(args, "min_bytes");
    if (!lex_int(value == NULL ? "0" : value, "min_bytes", 0, LEX_BYTES_MAX,
                 &criteria->min_bytes, err)) {
        return false;
    }
    value = args_get(args, "max_bytes");
    if (!lex_int(value == NULL ? "2000000000000" : value, "max_bytes", 0,
                 LEX_BYTES_MAX, &criteria->max_bytes, err)) {
        return false;
    }
    value = args_get(args, "depth");
    if (value != NULL) {
        criteria->has_depth = true;
        if (!lex_int(value, "depth", 0, LEX_DEPTH_MAX, &criteria->depth, err)) {
            return false;
        }
    }
    value = args_get(args, "sort");
    if (!lex_choice(value == NULL ? "bytes" : value, "sort", SORT_CHOICES, 5,
                    buffer, sizeof buffer, err)) {
        return false;
    }
    strcpy(criteria->sort, buffer);
    value = args_get(args, "order");
    if (!lex_choice(value == NULL ? "desc" : value, "order", ORDER_CHOICES, 2,
                    buffer, sizeof buffer, err)) {
        return false;
    }
    strcpy(criteria->order, buffer);
    value = args_get(args, "limit");
    if (!lex_int(value == NULL ? "5" : value, "limit", 1, LEX_LIMIT_MAX,
                 &criteria->limit, err)) {
        return false;
    }
    if (criteria->min_bytes > criteria->max_bytes) {
        err_set(err, ST_RANGE, "min_bytes exceeds max_bytes");
        return false;
    }
    return true;
}

bool srch_matches(const Entity *entity, const Criteria *criteria) {
    if (criteria->has_tier && strcmp(entity->tier, criteria->tier) != 0) {
        return false;
    }
    if (criteria->has_status && strcmp(entity->status, criteria->status) != 0) {
        return false;
    }
    if (criteria->has_depth && entity->depth != criteria->depth) {
        return false;
    }
    return entity->bytes >= criteria->min_bytes && entity->bytes <= criteria->max_bytes;
}

static bool fetch_sorted(const Registry *reg, Entity **out, size_t *out_n, CliError *err) {
    reg_sorted(reg, out, out_n);
    if (*out_n > 0 && *out == NULL) {
        err_set(err, ST_LIMIT, "sort allocation failed");
        return false;
    }
    return true;
}

bool srch_filter(const Registry *reg, const Args *args, FilterResult *result, CliError *err) {
    Criteria criteria;
    Entity *sorted = NULL;
    Entity *matched = NULL;
    size_t sorted_n = 0;
    size_t matched_n = 0;
    size_t shown;
    size_t i;
    memset(result, 0, sizeof *result);
    if (!srch_parse(args, &criteria, err)) {
        return false;
    }
    if (!fetch_sorted(reg, &sorted, &sorted_n, err)) {
        return false;
    }
    if (sorted_n > 0) {
        matched = (Entity *)malloc(sorted_n * sizeof(Entity));
        if (matched == NULL) {
            free(sorted);
            err_set(err, ST_LIMIT, "filter allocation failed");
            return false;
        }
    }
    for (i = 0; i < sorted_n; ++i) {
        if (srch_matches(&sorted[i], &criteria)) {
            matched[matched_n] = sorted[i];
            matched_n += 1;
        }
    }
    free(sorted);
    srch_order(matched, matched_n, criteria.sort, criteria.order);
    result->count = (int64_t)matched_n;
    for (i = 0; i < matched_n; ++i) {
        result->total += matched[i].bytes;
    }
    shown = (size_t)criteria.limit < matched_n ? (size_t)criteria.limit : matched_n;
    if (shown > 0) {
        result->rows = (Entity *)malloc(shown * sizeof(Entity));
        result->ranks = (int64_t *)malloc(shown * sizeof(int64_t));
        if (result->rows == NULL || result->ranks == NULL) {
            free(result->rows);
            free(result->ranks);
            free(matched);
            memset(result, 0, sizeof *result);
            err_set(err, ST_LIMIT, "filter output allocation failed");
            return false;
        }
        memcpy(result->rows, matched, shown * sizeof(Entity));
        for (i = 0; i < shown; ++i) {
            result->ranks[i] = (int64_t)i + 1;
        }
    }
    result->shown = shown;
    free(matched);
    return true;
}

void srch_ancestors(const Registry *reg, Entity **out, size_t *out_n) {
    Entity *rows = NULL;
    size_t n = 0;
    reg_sorted(reg, &rows, &n);
    srch_order(rows, n, "bytes", "desc");
    *out = rows;
    *out_n = n;
}

bool srch_rank(const Registry *reg, const char *id, int64_t *rank, int64_t *of,
               CliError *err) {
    Entity *rows = NULL;
    size_t n = 0;
    size_t i;
    srch_ancestors(reg, &rows, &n);
    if (n > 0 && rows == NULL) {
        err_set(err, ST_LIMIT, "rank allocation failed");
        return false;
    }
    for (i = 0; i < n; ++i) {
        if (strcmp(rows[i].id, id) == 0) {
            *rank = (int64_t)i + 1;
            *of = (int64_t)n;
            free(rows);
            return true;
        }
    }
    free(rows);
    err_set(err, ST_NOT_FOUND, "unknown id %s", id);
    return false;
}
