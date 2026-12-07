#include "common.h"

int srch_evaluate(int64_t value, const char *op, int64_t wanted) {
    if (strcmp(op, "LT") == 0) return value < wanted;
    if (strcmp(op, "LE") == 0) return value <= wanted;
    if (strcmp(op, "EQ") == 0) return value == wanted;
    if (strcmp(op, "NE") == 0) return value != wanted;
    if (strcmp(op, "GE") == 0) return value >= wanted;
    return value > wanted;
}

static bool srch_valid_operator(const char *op) {
    return strcmp(op, "LT") == 0 || strcmp(op, "LE") == 0 ||
           strcmp(op, "EQ") == 0 || strcmp(op, "NE") == 0 ||
           strcmp(op, "GE") == 0 || strcmp(op, "GT") == 0;
}

void srch_filter(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!lex_is_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    DomDataset *dataset = reg_find(&engine->registry, tokens[1]);
    if (dataset == NULL) {
        printf("ERR NO_DATASET\n");
        return;
    }
    int64_t column = 0;
    int64_t wanted = 0;
    const char *code = lex_unsigned(tokens[2], 1, dataset->ncols, &column);
    if (code == NULL) {
        code = lex_signed(tokens[4], DOM_MIN_CELL, DOM_MAX_CELL, &wanted);
    }
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    char op[8];
    snprintf(op, sizeof(op), "%s", tokens[3]);
    lex_upper(op);
    if (!srch_valid_operator(op)) {
        printf("ERR OP\n");
        return;
    }
    const int index = (int)column - 1;
    int matches = 0;
    for (int row = 0; row < dataset->nrows; row += 1) {
        if (srch_evaluate(dataset->rows[row].vals[index], op, wanted)) {
            matches += 1;
        }
    }
    printf("FILTER %s col=%" PRId64 " matches=%d\n", dataset->id, column, matches);
    for (int row = 0; row < dataset->nrows; row += 1) {
        if (!srch_evaluate(dataset->rows[row].vals[index], op, wanted)) {
            continue;
        }
        char encoded[256];
        dom_encode(dataset->rows[row].vals, dataset->ncols, encoded, sizeof(encoded));
        printf("ROW %s %s\n", dataset->rows[row].id, encoded);
    }
}

void srch_compare(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!lex_is_id(tokens[1]) || !lex_is_id(tokens[2])) {
        printf("ERR ID\n");
        return;
    }
    DomDataset *left = reg_find(&engine->registry, tokens[1]);
    DomDataset *right = reg_find(&engine->registry, tokens[2]);
    if (left == NULL || right == NULL) {
        printf("ERR NO_DATASET\n");
        return;
    }
    if (left->ncols != right->ncols) {
        printf("ERR SHAPE\n");
        return;
    }
    int common = 0;
    for (int row = 0; row < left->nrows; row += 1) {
        if (dom_find(right, left->rows[row].id) != NULL) {
            common += 1;
        }
    }
    const int only_left = left->nrows - common;
    const int only_right = right->nrows - common;
    int diffs[DOM_MAX_COLS] = {0};
    int64_t max_delta[DOM_MAX_COLS] = {0};
    int64_t total = 0;
    for (int col = 0; col < left->ncols; col += 1) {
        for (int row = 0; row < left->nrows; row += 1) {
            DomRow *other = dom_find(right, left->rows[row].id);
            if (other == NULL) {
                continue;
            }
            const int64_t delta = llabs(left->rows[row].vals[col] - other->vals[col]);
            if (delta != 0) {
                diffs[col] += 1;
            }
            if (delta > max_delta[col]) {
                max_delta[col] = delta;
            }
        }
        total += diffs[col];
    }
    printf("CMP %s %s cols=%d common=%d only_left=%d only_right=%d diffs=%" PRId64 "\n",
           left->id, right->id, left->ncols, common, only_left, only_right, total);
    for (int col = 0; col < left->ncols; col += 1) {
        printf("COL %d diffs=%d maxdelta=%" PRId64 "\n", col + 1, diffs[col], max_delta[col]);
    }
}
