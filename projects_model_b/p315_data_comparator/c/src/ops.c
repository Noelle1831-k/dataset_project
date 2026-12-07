#include "common.h"

static void ops_error(const char *code) {
    printf("ERR %s\n", code);
}

static bool ops_ids(char **tokens, int ntok, int first, int second) {
    (void)ntok;
    if (!lex_is_id(tokens[first])) {
        return false;
    }
    if (second >= 0 && !lex_is_id(tokens[second])) {
        return false;
    }
    return true;
}

void ops_register(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 3) {
        ops_error("ARGS");
        return;
    }
    if (!ops_ids(tokens, ntok, 1, -1)) {
        ops_error("ID");
        return;
    }
    int64_t width = 0;
    const char *code = lex_unsigned(tokens[2], 1, DOM_MAX_COLS, &width);
    if (code != NULL) {
        ops_error(code);
        return;
    }
    if (reg_contains(&engine->registry, tokens[1])) {
        ops_error("EXISTS");
        return;
    }
    DomDataset *dataset = reg_add(&engine->registry, tokens[1], (int)width);
    if (dataset == NULL) {
        ops_error("INTERNAL");
        return;
    }
    printf("OK REGISTER %s cols=%d\n", dataset->id, dataset->ncols);
}

void ops_upsert(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 4) {
        ops_error("ARGS");
        return;
    }
    if (!ops_ids(tokens, ntok, 1, 2)) {
        ops_error("ID");
        return;
    }
    DomDataset *dataset = reg_find(&engine->registry, tokens[1]);
    if (dataset == NULL) {
        ops_error("NO_DATASET");
        return;
    }
    int64_t values[DOM_MAX_COLS];
    const char *code = lex_columns(tokens[3], dataset->ncols, values);
    if (code != NULL) {
        ops_error(code);
        return;
    }
    DomRow *old = dom_find(dataset, tokens[2]);
    if (old != NULL && dom_same(old->vals, values, dataset->ncols)) {
        printf("OK UPSERT %s %s SAME\n", dataset->id, tokens[2]);
        return;
    }
    if (old == NULL) {
        (void)jrn_record(&engine->journal, dataset->id, tokens[2], 0, NULL, dataset->ncols);
        (void)dom_put(dataset, tokens[2], values);
        printf("OK UPSERT %s %s NEW\n", dataset->id, tokens[2]);
    } else {
        (void)jrn_record(&engine->journal, dataset->id, tokens[2], 1,
                         old->vals, dataset->ncols);
        (void)dom_put(dataset, tokens[2], values);
        printf("OK UPSERT %s %s UPDATE\n", dataset->id, tokens[2]);
    }
}

void ops_remove(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 3) {
        ops_error("ARGS");
        return;
    }
    if (!ops_ids(tokens, ntok, 1, 2)) {
        ops_error("ID");
        return;
    }
    DomDataset *dataset = reg_find(&engine->registry, tokens[1]);
    if (dataset == NULL) {
        ops_error("NO_DATASET");
        return;
    }
    DomRow *old = dom_find(dataset, tokens[2]);
    if (old == NULL) {
        ops_error("NO_ROW");
        return;
    }
    (void)jrn_record(&engine->journal, dataset->id, tokens[2], 1, old->vals, dataset->ncols);
    (void)dom_erase(dataset, tokens[2]);
    printf("OK REMOVE %s %s\n", dataset->id, tokens[2]);
}

void ops_rollback(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 3) {
        ops_error("ARGS");
        return;
    }
    if (!ops_ids(tokens, ntok, 1, -1)) {
        ops_error("ID");
        return;
    }
    DomDataset *dataset = reg_find(&engine->registry, tokens[1]);
    if (dataset == NULL) {
        ops_error("NO_DATASET");
        return;
    }
    int64_t steps = 0;
    const char *code = lex_unsigned(tokens[2], 0, 10000, &steps);
    if (code != NULL) {
        ops_error(code);
        return;
    }
    if (steps > 0 && jrn_count(&engine->journal, dataset->id) == 0) {
        ops_error("EMPTY");
        return;
    }
    const int applied = jrn_undo(&engine->journal, dataset, (int)steps);
    printf("OK ROLLBACK %s %d\n", dataset->id, applied);
}
