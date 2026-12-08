#include "common.h"

static bool valid_op(const char *op) {
    return strcmp(op, "eq") == 0 || strcmp(op, "ne") == 0
        || strcmp(op, "lt") == 0 || strcmp(op, "le") == 0
        || strcmp(op, "gt") == 0 || strcmp(op, "ge") == 0;
}

static bool cell_matches(const char *cell, int kind, const char *op,
                         int64_t wanted_num, const char *wanted_text) {
    if (kind == KIND_INT) {
        int64_t left = 0;
        lex_int(cell, &left, INT64_C(-1000000000), INT64_C(1000000000));
        if (strcmp(op, "eq") == 0) return left == wanted_num;
        if (strcmp(op, "ne") == 0) return left != wanted_num;
        if (strcmp(op, "lt") == 0) return left < wanted_num;
        if (strcmp(op, "le") == 0) return left <= wanted_num;
        if (strcmp(op, "gt") == 0) return left > wanted_num;
        return left >= wanted_num;
    }
    return strcmp(op, "eq") == 0 ? strcmp(cell, wanted_text) == 0
                                 : strcmp(cell, wanted_text) != 0;
}

StatusCode srch_filter(Registry *reg, const char *id, const char *col,
                       const char *op, const char *value, QueryResult *out) {
    out->nrows = 0;
    Dataset *dataset = reg_find(reg, id);
    if (dataset == NULL) return ST_NOT_FOUND;
    const int index = reg_column_index(dataset, col);
    if (index < 0) return ST_NOT_FOUND;
    if (!valid_op(op)) return ST_BAD_ARG;
    const int kind = dataset->cols[index].kind;
    int64_t wanted_num = 0;
    char wanted_text[MAX_TOKEN];
    if (kind == KIND_INT) {
        if (!lex_int(value, &wanted_num, INT64_C(-1000000000), INT64_C(1000000000))) {
            return ST_TYPE;
        }
    } else if (strcmp(op, "eq") != 0 && strcmp(op, "ne") != 0) {
        return ST_BAD_ARG;
    } else if (kind == KIND_BOOL) {
        if (!lex_bool(value, wanted_text)) return ST_TYPE;
    } else if (!lex_valid_str(value)) {
        return ST_TYPE;
    } else {
        strcpy(wanted_text, value);
    }
    for (int r = 0; r < dataset->nrows; ++r) {
        if (!cell_matches(dataset->cells[r][index], kind, op, wanted_num, wanted_text)) continue;
        char data[MAX_TOKEN];
        size_t used = 0;
        for (int c = 0; c < dataset->ncols; ++c) {
            if (c > 0 && used + 1 < MAX_TOKEN) data[used++] = '|';
            const size_t len = strlen(dataset->cells[r][c]);
            memcpy(data + used, dataset->cells[r][c], len);
            used += len;
        }
        data[used] = '\0';
        snprintf(out->rows[out->nrows], OUTPUT_LEN, "ROW row=%d data=%s", r, data);
        ++out->nrows;
    }
    snprintf(out->summary, OUTPUT_LEN, "OK FILTER id=%s col=%s matched=%d",
             id, col, out->nrows);
    return ST_OK;
}

typedef struct {
    int64_t value;
    int row;
} RankItem;

static int rank_compare(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    if (a->row != b->row) return a->row < b->row ? -1 : 1;
    return 0;
}

StatusCode srch_rank(Registry *reg, const char *id, const char *col,
                     const char *k_text, QueryResult *out) {
    out->nrows = 0;
    Dataset *dataset = reg_find(reg, id);
    if (dataset == NULL) return ST_NOT_FOUND;
    const int index = reg_column_index(dataset, col);
    if (index < 0) return ST_NOT_FOUND;
    if (dataset->cols[index].kind != KIND_INT) return ST_TYPE;
    int64_t k = 0;
    if (!lex_int(k_text, &k, 1, 1000)) return ST_BAD_ARG;
    if (dataset->nrows == 0) return ST_EMPTY;
    RankItem ordered[MAX_ROWS];
    for (int r = 0; r < dataset->nrows; ++r) {
        ordered[r].row = r;
        lex_int(dataset->cells[r][index], &ordered[r].value,
                INT64_C(-1000000000), INT64_C(1000000000));
    }
    qsort(ordered, (size_t)dataset->nrows, sizeof(RankItem), rank_compare);
    const int shown = k < dataset->nrows ? (int)k : dataset->nrows;
    for (int p = 0; p < shown; ++p) {
        const int row = ordered[p].row;
        snprintf(out->rows[p], OUTPUT_LEN, "RANK pos=%d row=%d value=%s",
                 p + 1, row, dataset->cells[row][index]);
    }
    out->nrows = shown;
    snprintf(out->summary, OUTPUT_LEN, "OK RANK id=%s col=%s shown=%d", id, col, shown);
    return ST_OK;
}
