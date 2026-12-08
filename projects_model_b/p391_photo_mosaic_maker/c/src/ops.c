#include "common.h"

void ops_init(Ops *ops, Registry *reg, JournalLog *journal) {
    ops->reg = reg;
    ops->journal = journal;
}

void ops_register_tile(Ops *ops, char *const *tok, int ntok, char *out,
                       size_t cap) {
    if (ntok != 6) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_ident(tok[1])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int r = 0;
    int g = 0;
    int b = 0;
    int64_t stock = 0;
    if (!lex_tile_args(tok + 2, ntok - 2, &r, &g, &b, &stock)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (reg_put_tile(ops->reg, tok[1], r, g, b, stock) == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    snprintf(out, cap, "OK TILE tid=%s r=%d g=%d b=%d stock=%" PRId64, tok[1],
             r, g, b, stock);
}

void ops_create_mosaic(Ops *ops, char *const *tok, int ntok, char *out,
                       size_t cap) {
    if (ntok != 5) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_ident(tok[1])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int64_t cols = 0;
    int64_t rows = 0;
    if (!lex_bounded(tok[2], 1, MAX_SIDE, &cols) ||
        !lex_bounded(tok[3], 1, MAX_SIDE, &rows)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!dom_valid_grid((int)cols, (int)rows)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int mode = 0;
    if (!lex_mode(tok[4], &mode)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (reg_mosaic(ops->reg, tok[1]) != NULL) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    Mosaic *mosaic =
        reg_add_mosaic(ops->reg, tok[1], (int)cols, (int)rows, mode);
    if (mosaic == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    snprintf(out, cap, "OK MOSAIC mid=%s cells=%d mode=%s", tok[1],
             mosaic->cols * mosaic->rows, tok[4]);
}

void ops_place(Ops *ops, char *const *tok, int ntok, char *out, size_t cap) {
    if (ntok != 4) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_ident(tok[1]) || !lex_ident(tok[3])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int64_t cell = 0;
    if (!lex_uint(tok[2], &cell)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Mosaic *mosaic = reg_mosaic(ops->reg, tok[1]);
    if (mosaic == NULL) {
        snprintf(out, cap, "ERR NO_MOSAIC");
        return;
    }
    if (cell >= (int64_t)(mosaic->cols * mosaic->rows)) {
        snprintf(out, cap, "ERR NO_CELL");
        return;
    }
    Tile *tile = reg_tile(ops->reg, tok[3]);
    if (tile == NULL) {
        snprintf(out, cap, "ERR NO_TILE");
        return;
    }
    if (tile->stock <= 0) {
        snprintf(out, cap, "ERR NO_STOCK");
        return;
    }
    char *slot = reg_slot(mosaic, (int)cell);
    char prev[MAX_IDENT + 1];
    snprintf(prev, sizeof(prev), "%s", slot);
    if (prev[0] != '\0') {
        Tile *previous = reg_tile(ops->reg, prev);
        if (previous != NULL) {
            previous->stock += 1;
        }
    }
    tile->stock -= 1;
    snprintf(slot, SLOT, "%s", tok[3]);
    jrn_record(ops->journal, tok[1], (int)cell, prev, tok[3]);
    snprintf(out, cap, "OK PLACE mid=%s cell=%d tid=%s stock_left=%" PRId64,
             tok[1], (int)cell, tok[3], tile->stock);
}

void ops_clear(Ops *ops, char *const *tok, int ntok, char *out, size_t cap) {
    if (ntok != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_ident(tok[1])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int64_t cell = 0;
    if (!lex_uint(tok[2], &cell)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Mosaic *mosaic = reg_mosaic(ops->reg, tok[1]);
    if (mosaic == NULL) {
        snprintf(out, cap, "ERR NO_MOSAIC");
        return;
    }
    if (cell >= (int64_t)(mosaic->cols * mosaic->rows)) {
        snprintf(out, cap, "ERR NO_CELL");
        return;
    }
    char *slot = reg_slot(mosaic, (int)cell);
    if (slot[0] == '\0') {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    char prev[MAX_IDENT + 1];
    snprintf(prev, sizeof(prev), "%s", slot);
    Tile *previous = reg_tile(ops->reg, prev);
    if (previous != NULL) {
        previous->stock += 1;
    }
    slot[0] = '\0';
    jrn_record(ops->journal, tok[1], (int)cell, prev, "");
    snprintf(out, cap, "OK CLEAR mid=%s cell=%d", tok[1], (int)cell);
}

void ops_rollback(Ops *ops, char *const *tok, int ntok, char *out, size_t cap) {
    if (ntok != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_ident(tok[1])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int64_t k = 0;
    if (!lex_rollback_args(tok + 1, 2, &k)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Mosaic *mosaic = reg_mosaic(ops->reg, tok[1]);
    if (mosaic == NULL) {
        snprintf(out, cap, "ERR NO_MOSAIC");
        return;
    }
    if (jrn_depth(ops->journal, tok[1]) == 0) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    int reverted = jrn_rollback(ops->journal, ops->reg, tok[1], k);
    snprintf(out, cap, "OK ROLLBACK mid=%s reverted=%d filled=%d", tok[1],
             reverted, reg_filled(mosaic));
}
