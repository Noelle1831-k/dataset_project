#include "common.h"

static StatusCode run_init(Game *game, const LexLine *line) {
    static const char *const required[] = {"rows", "cols", "pattern"};
    Puzzle puzzle;
    StatusCode status = lex_check_keys(line, required, 3, NULL, 0);
    int rows;
    int cols;
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "rows"), 1, MAX_ROWS, &rows);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "cols"), 1, MAX_COLS, &cols);
    if (status != ST_OK) return status;
    status = lex_decode_pattern(lex_get(line, "pattern"), rows, cols, &puzzle);
    if (status != ST_OK) return status;
    status = ops_init(game, &puzzle);
    if (status != ST_OK) return status;
    printf("OK INIT rows=%d cols=%d slots=%d\n", rows, cols, puzzle.slots);
    return ST_OK;
}

static StatusCode run_place(Game *game, const LexLine *line) {
    static const char *const required[] = {"id", "shape", "x", "y", "rot"};
    Piece piece;
    StatusCode status = lex_check_keys(line, required, 5, NULL, 0);
    int shape;
    int x;
    int y;
    int rot;
    if (status != ST_OK) return status;
    status = lex_parse_shape(lex_get(line, "shape"), &shape);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "x"), 0, 5, &x);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "y"), 0, 5, &y);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "rot"), 0, 3, &rot);
    if (status != ST_OK) return status;
    status = ops_place(game, lex_get(line, "id"), shape, x, y, rot, &piece);
    if (status != ST_OK) return status;
    printf("OK PLACE id=%s pieces=%d\n", piece.id, reg_count(&game->state.registry));
    return ST_OK;
}

static StatusCode run_shift(Game *game, const LexLine *line) {
    static const char *const required[] = {"id", "x", "y", "rot"};
    Piece piece;
    StatusCode status = lex_check_keys(line, required, 4, NULL, 0);
    int x;
    int y;
    int rot;
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "x"), 0, 5, &x);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "y"), 0, 5, &y);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_get(line, "rot"), 0, 3, &rot);
    if (status != ST_OK) return status;
    status = ops_shift(game, lex_get(line, "id"), x, y, rot, &piece);
    if (status != ST_OK) return status;
    printf("OK SHIFT id=%s x=%d y=%d rot=%d\n", piece.id, piece.x, piece.y, piece.rot);
    return ST_OK;
}

static StatusCode run_remove(Game *game, const LexLine *line) {
    static const char *const required[] = {"id"};
    Piece piece;
    StatusCode status = lex_check_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    status = ops_remove(game, lex_get(line, "id"), &piece);
    if (status != ST_OK) return status;
    printf("OK REMOVE id=%s pieces=%d\n", piece.id, reg_count(&game->state.registry));
    return ST_OK;
}

static StatusCode run_undo(Game *game, const LexLine *line) {
    static const char *const optional[] = {"n"};
    StatusCode status = lex_check_keys(line, NULL, 0, optional, 1);
    int steps = 1;
    if (status != ST_OK) return status;
    if (lex_get(line, "n") != NULL) {
        status = lex_parse_int(lex_get(line, "n"), 1, 32, &steps);
        if (status != ST_OK) return status;
    }
    status = ops_undo(game, steps);
    if (status != ST_OK) return status;
    printf("OK UNDO restored=%d pieces=%d\n", steps, reg_count(&game->state.registry));
    return ST_OK;
}

static StatusCode run_score(Game *game, const LexLine *line) {
    FitRecord records[MAX_PIECES];
    Summary summary;
    int count;
    StatusCode status = lex_check_keys(line, NULL, 0, NULL, 0);
    if (status != ST_OK) return status;
    if (!game->state.initialized) return ST_NO_PUZZLE;
    count = srch_scan(&game->state, records);
    met_evaluate(records, count, reg_count(&game->state.registry),
                 game->state.puzzle.slots, &summary);
    met_print_score(&summary, ops_alert(game, summary.fit_bp));
    return ST_OK;
}

static StatusCode run_list(Game *game, const LexLine *line) {
    static const char *const optional[] = {"shape", "status", "sort", "limit"};
    FitRecord scanned[MAX_PIECES];
    FitRecord matched[MAX_PIECES];
    StatusCode status = lex_check_keys(line, NULL, 0, optional, 4);
    const char *raw;
    int shape = 0;
    int cls = 0;
    int mode = 0;
    int limit = -1;
    int total;
    int count;
    const int *shape_ptr = NULL;
    const int *cls_ptr = NULL;
    if (status != ST_OK) return status;
    if (!game->state.initialized) return ST_NO_PUZZLE;
    raw = lex_get(line, "shape");
    if (raw != NULL) {
        status = lex_parse_shape(raw, &shape);
        if (status != ST_OK) return status;
        shape_ptr = &shape;
    }
    raw = lex_get(line, "status");
    if (raw != NULL) {
        status = srch_status_code(raw, &cls);
        if (status != ST_OK) return status;
        cls_ptr = &cls;
    }
    raw = lex_get(line, "sort");
    if (raw != NULL) {
        status = srch_sort_mode(raw, &mode);
        if (status != ST_OK) return status;
    }
    raw = lex_get(line, "limit");
    if (raw != NULL) {
        status = lex_parse_int(raw, 1, 64, &limit);
        if (status != ST_OK) return status;
    }
    count = srch_scan(&game->state, scanned);
    total = srch_filter(scanned, count, shape_ptr, cls_ptr, matched);
    srch_sort(matched, total, mode);
    count = srch_top_k(matched, total, limit);
    met_print_list(matched, count, total);
    return ST_OK;
}

static StatusCode dispatch(Game *game, const LexLine *line, int *stop) {
    *stop = 0;
    if (strcmp(line->command, "INIT") == 0) return run_init(game, line);
    if (strcmp(line->command, "PLACE") == 0) return run_place(game, line);
    if (strcmp(line->command, "SHIFT") == 0) return run_shift(game, line);
    if (strcmp(line->command, "REMOVE") == 0) return run_remove(game, line);
    if (strcmp(line->command, "UNDO") == 0) return run_undo(game, line);
    if (strcmp(line->command, "SCORE") == 0) return run_score(game, line);
    if (strcmp(line->command, "LIST") == 0) return run_list(game, line);
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) return ST_BAD_ARG;
        *stop = 1;
        return ST_OK;
    }
    return ST_COMMAND;
}

int main(void) {
    Game game;
    char raw[MAX_LINE];
    memset(&game, 0, sizeof(game));
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        int stop = 0;
        StatusCode status = lex_parse_line(raw, &line);
        if (status == ST_OK && line.command[0] == '\0') continue;
        if (status == ST_OK) status = dispatch(&game, &line, &stop);
        if (status != ST_OK) printf("ERR %s\n", st_text(status));
        if (stop) break;
    }
    return 0;
}
