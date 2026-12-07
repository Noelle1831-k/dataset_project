#include "common.h"

static int srch_mode = 0;

static int srch_compare_rows(const void *left, const void *right) {
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    if (srch_mode == 0 || srch_mode == 1) {
        const int64_t area_a = dom_area(a);
        const int64_t area_b = dom_area(b);
        if (area_a != area_b) {
            if (srch_mode == 0) {
                return area_a > area_b ? -1 : 1;
            }
            return area_a < area_b ? -1 : 1;
        }
    }
    int cmp = strcmp(a->ident, b->ident);
    return srch_mode == 2 ? -cmp : cmp;
}

static void srch_sort(Shape *rows, int count, int mode) {
    srch_mode = mode;
    qsort(rows, (size_t)count, sizeof(Shape), srch_compare_rows);
}

StatusCode srch_filter(Registry *reg, const Command *cmd, Shape *rows, int *count,
                       char error[8]) {
    const char *allowed[] = {"type", "min_area", "max_area", "sort", "top"};
    if (lex_require_keys(cmd, allowed, 5, NULL, 0, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *kind = lex_arg(cmd, "type");
    if (kind != NULL && strcmp(kind, "rect") != 0 &&
        strcmp(kind, "circle") != 0 && strcmp(kind, "polygon") != 0) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    int64_t lower = 0;
    int64_t upper = 0;
    bool bounded_upper = false;
    if (lex_has_arg(cmd, "min_area") &&
        lex_parse_int(lex_arg(cmd, "min_area"), 0, 2000000000, &lower) != ST_OK) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_arg(cmd, "max_area")) {
        if (lex_parse_int(lex_arg(cmd, "max_area"), 0, 2000000000,
                          &upper) != ST_OK) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
        bounded_upper = true;
    }
    if (bounded_upper && lower > upper) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    const char *sort_name = lex_has_arg(cmd, "sort") ? lex_arg(cmd, "sort") : "id_asc";
    int mode = 3;
    if (strcmp(sort_name, "area_desc") == 0) {
        mode = 0;
    } else if (strcmp(sort_name, "area_asc") == 0) {
        mode = 1;
    } else if (strcmp(sort_name, "id_desc") == 0) {
        mode = 2;
    } else if (strcmp(sort_name, "id_asc") != 0) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    int limit = 0;
    bool bounded = false;
    if (lex_has_arg(cmd, "top")) {
        int64_t raw = 0;
        if (lex_parse_int(lex_arg(cmd, "top"), 1, 100, &raw) != ST_OK) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
        limit = (int)raw;
        bounded = true;
    }
    int kept = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Shape *shape = &reg->items[i];
        if (kind != NULL && strcmp(dom_kind_name(shape->kind), kind) != 0) {
            continue;
        }
        const int64_t area = dom_area(shape);
        if (area < lower || (bounded_upper && area > upper)) {
            continue;
        }
        rows[kept++] = *shape;
    }
    srch_sort(rows, kept, mode);
    if (bounded && kept > limit) {
        kept = limit;
    }
    *count = kept;
    return ST_OK;
}

int srch_leaderboard(Registry *reg, Shape *rows, int wanted) {
    int count = 0;
    for (int i = 0; i < reg->count && count < REG_MAX; ++i) {
        rows[count++] = reg->items[i];
    }
    srch_sort(rows, count, 0);
    if (wanted < count) {
        count = wanted;
    }
    return count;
}
