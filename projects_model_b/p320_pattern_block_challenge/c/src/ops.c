#include "common.h"

static bool ensure_init(const Game *game, Error *err) {
    if (!game->initialized) {
        err_set(err, "NO_INIT");
        return false;
    }
    return true;
}

bool ops_init(Game *game, const Args *args, char *out, size_t cap, Error *err) {
    int level;
    if (!lex_need_int(args, "level", &level, err)) return false;
    if (level < 1 || level > 18) { err_set(err, "BOUNDS"); return false; }
    game->level = level;
    game->rows = dom_level_rows(level);
    game->cols = dom_level_cols(level);
    game->initialized = true;
    reg_clear(&game->registry);
    jrn_clear(&game->journal);
    snprintf(out, cap, "OK INIT level=%d rows=%d cols=%d target=%d blocks=0 coverage=0",
             level, game->rows, game->cols, game->rows * game->cols);
    return true;
}

bool ops_place(Game *game, const Args *args, char *out, size_t cap, Error *err) {
    static const char *const kinds[] = {"tri", "rhom", "trap", "hex"};
    int id, rot, row, col;
    char kind[8];
    Shape shape;
    Block block;
    int i;
    if (!ensure_init(game, err)) return false;
    if (!lex_need_int(args, "id", &id, err)) return false;
    if (!lex_enum(args, "kind", kinds, 4, kind, sizeof(kind), err)) return false;
    if (!lex_need_int(args, "rot", &rot, err)) return false;
    if (!lex_need_int(args, "row", &row, err)) return false;
    if (!lex_need_int(args, "col", &col, err)) return false;
    if (id < 1 || id > ID_MAX || rot < 0 || rot > 3) { err_set(err, "BOUNDS"); return false; }
    if (row < 0 || col < 0 || row > 99 || col > 99) { err_set(err, "BOUNDS"); return false; }
    if (reg_find(&game->registry, id) != NULL) { err_set(err, "DUP"); return false; }
    dom_footprint(kind, rot, row, col, &shape);
    if (!dom_fit(&shape, game->rows, game->cols)) { err_set(err, "BOUNDS"); return false; }
    for (i = 0; i < shape.count; i++) {
        if (reg_occupied(&game->registry, shape.items[i].row, shape.items[i].col, -1)) {
            err_set(err, "OCCUPIED");
            return false;
        }
    }
    if (!jrn_record(game)) { err_set(err, "ARG"); return false; }
    block = dom_make_block(id, kind, rot, row, col, "placed");
    if (!reg_add(&game->registry, &block)) { err_set(err, "ARG"); return false; }
    snprintf(out, cap, "OK PLACE id=%d kind=%s rot=%d row=%d col=%d area=%d coverage=%d target=%d",
             id, kind, rot, row, col, block.area, reg_coverage(&game->registry), game->rows * game->cols);
    return true;
}

bool ops_move(Game *game, const Args *args, char *out, size_t cap, Error *err) {
    int id, row, col, rot;
    Block *block;
    Shape shape;
    int i;
    if (!ensure_init(game, err)) return false;
    if (!lex_need_int(args, "id", &id, err)) return false;
    if (!lex_need_int(args, "row", &row, err)) return false;
    if (!lex_need_int(args, "col", &col, err)) return false;
    block = reg_find(&game->registry, id);
    if (block == NULL || strcmp(block->status, "placed") != 0) { err_set(err, "NOT_FOUND"); return false; }
    if (!lex_opt_int(args, "rot", block->rot, &rot, err)) return false;
    if (rot < 0 || rot > 3 || row < 0 || col < 0 || row > 99 || col > 99) {
        err_set(err, "BOUNDS");
        return false;
    }
    dom_footprint(block->kind, rot, row, col, &shape);
    if (!dom_fit(&shape, game->rows, game->cols)) { err_set(err, "BOUNDS"); return false; }
    for (i = 0; i < shape.count; i++) {
        if (reg_occupied(&game->registry, shape.items[i].row, shape.items[i].col, id)) {
            err_set(err, "OCCUPIED");
            return false;
        }
    }
    if (!jrn_record(game)) { err_set(err, "ARG"); return false; }
    block->rot = rot;
    block->row = row;
    block->col = col;
    snprintf(out, cap, "OK MOVE id=%d kind=%s rot=%d row=%d col=%d coverage=%d target=%d",
             id, block->kind, rot, row, col, reg_coverage(&game->registry), game->rows * game->cols);
    return true;
}

bool ops_remove(Game *game, const Args *args, char *out, size_t cap, Error *err) {
    int id;
    Block *block;
    if (!ensure_init(game, err)) return false;
    if (!lex_need_int(args, "id", &id, err)) return false;
    block = reg_find(&game->registry, id);
    if (block == NULL || strcmp(block->status, "placed") != 0) { err_set(err, "NOT_FOUND"); return false; }
    if (!jrn_record(game)) { err_set(err, "ARG"); return false; }
    strncpy(block->status, "removed", sizeof(block->status) - 1);
    block->status[sizeof(block->status) - 1] = '\0';
    snprintf(out, cap, "OK REMOVE id=%d status=removed coverage=%d target=%d",
             id, reg_coverage(&game->registry), game->rows * game->cols);
    return true;
}
