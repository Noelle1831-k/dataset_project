#include "common.h"

static int cmp_int64(int64_t left, int64_t right) {
    return (left > right) - (left < right);
}

static int compare_primary(const Piece *left, const Piece *right,
                           SortField field) {
    if (field == SORT_ID) {
        return strcmp(left->id, right->id);
    }
    if (field == SORT_X) {
        return cmp_int64(left->x, right->x);
    }
    if (field == SORT_Y) {
        return cmp_int64(left->y, right->y);
    }
    if (field == SORT_VALUE) {
        return cmp_int64(left->value, right->value);
    }
    if (field == SORT_COST) {
        return cmp_int64(left->cost, right->cost);
    }
    if (field == SORT_POINTS) {
        return cmp_int64(dom_points(left), dom_points(right));
    }
    return cmp_int64(dom_status_code(left->status),
                     dom_status_code(right->status));
}

static int compare_pieces(const Piece *left, const Piece *right,
                          const QueryOptions *options) {
    int primary = compare_primary(left, right, options->field);
    if (primary != 0) {
        return options->descending ? -primary : primary;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_parse_query(const LexLine *line, QueryOptions *options) {
    for (int i = 0; i < line->argc; ++i) {
        const char *key = line->keys[i];
        if (strcmp(key, "kind") != 0 && strcmp(key, "status") != 0 &&
            strcmp(key, "min_value") != 0 && strcmp(key, "sort") != 0 &&
            strcmp(key, "order") != 0 && strcmp(key, "limit") != 0) {
            return ST_SYNTAX;
        }
    }
    options->kind_any = true;
    options->kind = KIND_TILE;
    options->status_any = true;
    options->status = PIECE_STAGED;
    options->min_value = 0;
    options->field = SORT_ID;
    options->descending = false;
    options->limit = -1;
    if (lex_has(line, "kind")) {
        char upper[MAX_VALUE];
        snprintf(upper, sizeof(upper), "%s", lex_get(line, "kind"));
        for (size_t i = 0; upper[i] != '\0'; ++i) {
            upper[i] = (char)toupper((unsigned char)upper[i]);
        }
        if (strcmp(upper, "ANY") != 0) {
            options->kind_any = false;
            Kind kind;
            StatusCode status = lex_kind_arg(line, "kind", &kind);
            if (status != ST_OK) {
                return status;
            }
            options->kind = kind;
        }
    }
    if (lex_has(line, "status")) {
        char upper[MAX_VALUE];
        snprintf(upper, sizeof(upper), "%s", lex_get(line, "status"));
        for (size_t i = 0; upper[i] != '\0'; ++i) {
            upper[i] = (char)toupper((unsigned char)upper[i]);
        }
        if (strcmp(upper, "ANY") == 0) {
            options->status_any = true;
        } else if (strcmp(upper, "STAGED") == 0) {
            options->status_any = false;
            options->status = PIECE_STAGED;
        } else if (strcmp(upper, "PLAYED") == 0) {
            options->status_any = false;
            options->status = PIECE_PLAYED;
        } else {
            return ST_BOUNDS;
        }
    }
    if (lex_has(line, "min_value")) {
        StatusCode status = lex_int_arg(line, "min_value", 0, 999,
                                       &options->min_value);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(line, "sort")) {
        char lower[MAX_VALUE];
        snprintf(lower, sizeof(lower), "%s", lex_get(line, "sort"));
        for (size_t i = 0; lower[i] != '\0'; ++i) {
            lower[i] = (char)tolower((unsigned char)lower[i]);
        }
        if (strcmp(lower, "id") == 0) {
            options->field = SORT_ID;
        } else if (strcmp(lower, "x") == 0) {
            options->field = SORT_X;
        } else if (strcmp(lower, "y") == 0) {
            options->field = SORT_Y;
        } else if (strcmp(lower, "value") == 0) {
            options->field = SORT_VALUE;
        } else if (strcmp(lower, "cost") == 0) {
            options->field = SORT_COST;
        } else if (strcmp(lower, "points") == 0) {
            options->field = SORT_POINTS;
        } else if (strcmp(lower, "status") == 0) {
            options->field = SORT_STATUS;
        } else {
            return ST_BOUNDS;
        }
    }
    if (lex_has(line, "order")) {
        char lower[MAX_VALUE];
        snprintf(lower, sizeof(lower), "%s", lex_get(line, "order"));
        for (size_t i = 0; lower[i] != '\0'; ++i) {
            lower[i] = (char)tolower((unsigned char)lower[i]);
        }
        if (strcmp(lower, "asc") == 0) {
            options->descending = false;
        } else if (strcmp(lower, "desc") == 0) {
            options->descending = true;
        } else {
            return ST_BOUNDS;
        }
    }
    if (lex_has(line, "limit")) {
        int64_t limit = 0;
        StatusCode status = lex_int_arg(line, "limit", 0, 1000, &limit);
        if (status != ST_OK) {
            return status;
        }
        options->limit = (int)limit;
    }
    return ST_OK;
}

size_t srch_run(const Registry *reg, const QueryOptions *options,
                const Piece **selected, size_t capacity) {
    size_t count = 0;
    for (int i = 0; i < reg->count && count < capacity; ++i) {
        const Piece *piece = &reg->items[i];
        if (!options->kind_any && piece->kind != options->kind) {
            continue;
        }
        if (!options->status_any && piece->status != options->status) {
            continue;
        }
        if ((int64_t)piece->value < options->min_value) {
            continue;
        }
        selected[count] = piece;
        ++count;
    }
    for (size_t i = 1; i < count; ++i) {
        const Piece *key = selected[i];
        size_t j = i;
        while (j > 0 && compare_pieces(selected[j - 1], key, options) > 0) {
            selected[j] = selected[j - 1];
            --j;
        }
        selected[j] = key;
    }
    if (options->limit >= 0 && count > (size_t)options->limit) {
        count = (size_t)options->limit;
    }
    return count;
}
