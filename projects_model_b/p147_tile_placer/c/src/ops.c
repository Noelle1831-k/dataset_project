#include "common.h"

static const char *const PLACE_KEYS[] = {"player", "tile", "row", "col"};
static const char *const REMOVE_KEYS[] = {"row", "col"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

const char *ops_place(Registry *reg, JournalLog *journal, const ParsedLine *line,
                      PlaceResult *result) {
    const char *error = NULL;
    const char *tile_raw = NULL;
    int64_t player;
    int64_t row;
    int64_t col;
    int tile;
    Placement adjacent[4];
    int adjacent_count;
    int horizontal;
    int vertical;
    int64_t points;
    Placement placement;
    reg_ensure(reg, &error);
    if (error != NULL) {
        return error;
    }
    error = lex_allow_only(line, PLACE_KEYS, 4);
    if (error == NULL) {
        error = lex_require_keys(line, PLACE_KEYS, 4);
    }
    if (error != NULL) {
        return error;
    }
    error = lex_decode_int(line, "player", true, 0, &player);
    if (error == NULL) {
        error = lex_decode_int(line, "row", true, 0, &row);
    }
    if (error == NULL) {
        error = lex_decode_int(line, "col", true, 0, &col);
    }
    if (error != NULL) {
        return error;
    }
    error = lex_in_range(player, 1, reg->player_count);
    if (error == NULL) {
        error = lex_in_range(row, 0, reg->rows - 1);
    }
    if (error == NULL) {
        error = lex_in_range(col, 0, reg->cols - 1);
    }
    if (error != NULL) {
        return error;
    }
    error = lex_find(line, "tile", &tile_raw);
    if (error != NULL) {
        return "ARG";
    }
    error = dom_normalize_tile(tile_raw, &tile);
    if (error != NULL) {
        return error;
    }
    if ((int)player != reg->turn) {
        return "TURN";
    }
    {
        Cell *slot = reg_cell(reg, (int)row, (int)col);
        if (slot->occupied) {
            return "OCCUPIED";
        }
    }
    adjacent_count = reg_adjacent(reg, (int)row, (int)col, adjacent, 4);
    horizontal = 1 + reg_run_length(reg, (int)row, (int)col, 0, -1, tile);
    horizontal += reg_run_length(reg, (int)row, (int)col, 0, 1, tile);
    vertical = 1 + reg_run_length(reg, (int)row, (int)col, -1, 0, tile);
    vertical += reg_run_length(reg, (int)row, (int)col, 1, 0, tile);
    points = dom_placement_points(tile, adjacent, adjacent_count, horizontal, vertical);
    if (!jrn_record(journal, reg, "PLACE", "player")) {
        return "FULL";
    }
    placement.player = (int)player;
    placement.tile = tile;
    placement.row = (int)row;
    placement.col = (int)col;
    placement.points = points;
    reg_add_placement(reg, &placement);
    reg->turn = (int)player % reg->player_count + 1;
    result->placement = placement;
    result->score = reg_player(reg, (int)player)->score;
    result->turn = reg->turn;
    result->filled = reg_filled(reg);
    return NULL;
}

const char *ops_remove(Registry *reg, JournalLog *journal, const ParsedLine *line,
                       RemoveResult *result) {
    const char *error = NULL;
    int64_t row;
    int64_t col;
    Cell *slot;
    Placement removed;
    reg_ensure(reg, &error);
    if (error != NULL) {
        return error;
    }
    error = lex_allow_only(line, REMOVE_KEYS, 2);
    if (error == NULL) {
        error = lex_require_keys(line, REMOVE_KEYS, 2);
    }
    if (error != NULL) {
        return error;
    }
    error = lex_decode_int(line, "row", true, 0, &row);
    if (error == NULL) {
        error = lex_decode_int(line, "col", true, 0, &col);
    }
    if (error != NULL) {
        return error;
    }
    error = lex_in_range(row, 0, reg->rows - 1);
    if (error == NULL) {
        error = lex_in_range(col, 0, reg->cols - 1);
    }
    if (error != NULL) {
        return error;
    }
    slot = reg_cell(reg, (int)row, (int)col);
    if (!slot->occupied) {
        return "EMPTY";
    }
    if (!jrn_record(journal, reg, "REMOVE", "row/col")) {
        return "FULL";
    }
    removed = reg_drop_placement(reg, (int)row, (int)col);
    result->placement = removed;
    result->score = reg_player(reg, removed.player)->score;
    result->filled = reg_filled(reg);
    return NULL;
}

const char *ops_rollback(Registry *reg, JournalLog *journal, const ParsedLine *line,
                         int64_t *steps, int64_t *entries) {
    const char *error = NULL;
    int64_t requested;
    reg_ensure(reg, &error);
    if (error != NULL) {
        return error;
    }
    error = lex_allow_only(line, ROLLBACK_KEYS, 1);
    if (error == NULL) {
        error = lex_decode_int(line, "steps", true, 0, &requested);
    }
    if (error != NULL) {
        return error;
    }
    if (requested < 0 || requested > jrn_count(journal)) {
        return "RANGE";
    }
    error = jrn_rollback(journal, reg, requested, steps);
    if (error != NULL) {
        return error;
    }
    *entries = jrn_count(journal);
    return NULL;
}
