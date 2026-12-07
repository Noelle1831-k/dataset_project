#include "common.h"

static const char *INIT_KEYS[] = {"rows", "cols", "level", "colors"};
static const char *LINK_KEYS[] = {"r1", "c1", "r2", "c2"};
static const char *UNDO_KEYS[] = {"n"};
static const char *QUERY_KEYS[] = {"id", "color", "min_size", "sort", "limit"};

static StatusCode make_coordinate(int64_t raw, int *out) {
    if (raw < (int64_t)INT_MIN + 1 || raw > (int64_t)INT_MAX) return ST_BOUNDS;
    *out = (int)raw - 1;
    return ST_OK;
}

static StatusCode handle_init(Game *game, const Parsed *parsed) {
    StatusCode status = lex_ensure(parsed, INIT_KEYS, 4);
    if (status != ST_OK) return status;
    int64_t rows = 6, cols = 6, level = 1, colors = 3;
    status = lex_get_int(parsed, "rows", 6, &rows);
    if (status == ST_OK) status = lex_get_int(parsed, "cols", 6, &cols);
    if (status == ST_OK) status = lex_get_int(parsed, "level", 1, &level);
    if (status == ST_OK) status = lex_get_int(parsed, "colors", 3, &colors);
    if (status != ST_OK) return status;
    status = lex_range(rows, 4, 8, &rows);
    if (status == ST_OK) status = lex_range(cols, 4, 8, &cols);
    if (status == ST_OK) status = lex_range(level, 1, 5, &level);
    if (status == ST_OK) status = lex_range(colors, 2, 4, &colors);
    if (status != ST_OK) return status;
    Board *board = NULL;
    status = ops_start(game, (int)rows, (int)cols, (int)level, (int)colors, &board);
    if (status != ST_OK) return status;
    printf("INIT rows=%d cols=%d level=%d colors=%d moves=%" PRId64 " target=%" PRId64 "\n",
           board->rows, board->cols, board->level, board->colors, board->moves, board->target);
    return ST_OK;
}

static StatusCode handle_link(Game *game, const Parsed *parsed) {
    StatusCode status = lex_ensure(parsed, LINK_KEYS, 4);
    if (status != ST_OK) return status;
    int64_t raw[4];
    for (int i = 0; i < 4; ++i) {
        status = lex_required_int(parsed, LINK_KEYS[i], &raw[i]);
        if (status != ST_OK) return status;
    }
    int coords[4];
    for (int i = 0; i < 4; ++i) {
        status = make_coordinate(raw[i], &coords[i]);
        if (status != ST_OK) return status;
    }
    LinkEvent event;
    status = ops_link(game, coords[0], coords[1], coords[2], coords[3], &event);
    if (status != ST_OK) return status;
    printf("LINK id=%s color=%d size=%d combo=%d gain=%" PRId64 " score=%" PRId64
           " moves=%" PRId64 "\n",
           event.id, event.color, event.size, event.combo, event.gain, event.score, event.moves);
    if (event.combo >= 3) printf("ALERT COMBO combo=%d\n", event.combo);
    if (event.crossed) {
        printf("ALERT TARGET score=%" PRId64 " target=%" PRId64 "\n", event.score, event.target);
    }
    if (event.moves == 0) printf("ALERT MOVES_LEFT moves=0\n");
    return ST_OK;
}

static StatusCode handle_undo(Game *game, const Parsed *parsed) {
    StatusCode status = lex_ensure(parsed, UNDO_KEYS, 1);
    if (status != ST_OK) return status;
    int64_t count = 1;
    status = lex_get_int(parsed, "n", 1, &count);
    if (status == ST_OK) status = lex_range(count, 1, 100, &count);
    if (status != ST_OK) return status;
    UndoEvent event;
    status = ops_undo(game, (int)count, &event);
    if (status != ST_OK) return status;
    printf("UNDO count=%d depth=%d score=%" PRId64 " moves=%" PRId64 "\n",
           event.count, event.depth, event.score, event.moves);
    return ST_OK;
}

static StatusCode handle_query(Game *game, const Parsed *parsed) {
    Board *board = NULL;
    StatusCode status = ops_require(game, &board);
    if (status != ST_OK) return status;
    status = lex_ensure(parsed, QUERY_KEYS, 5);
    if (status != ST_OK) return status;
    Link links[MAX_LINKS];
    int count = reg_snapshot(&game->registry, links);
    if (lex_has(parsed, "id")) {
        Link *found = NULL;
        status = reg_get(&game->registry, lex_raw(parsed, "id"), &found);
        if (status != ST_OK) return status;
        links[0] = *found;
        count = 1;
    }
    int color = -1;
    if (lex_has(parsed, "color")) {
        int64_t value = 0;
        status = lex_get_int(parsed, "color", 0, &value);
        if (status == ST_OK) status = lex_range(value, 1, board->colors, &value);
        if (status != ST_OK) return status;
        color = (int)value;
    }
    int min_size = -1;
    if (lex_has(parsed, "min_size")) {
        int64_t value = 0;
        status = lex_get_int(parsed, "min_size", 0, &value);
        if (status == ST_OK) status = lex_range(value, 1, 64, &value);
        if (status != ST_OK) return status;
        min_size = (int)value;
    }
    char mode[16] = "score";
    if (lex_has(parsed, "sort")) {
        const char *raw_mode = lex_raw(parsed, "sort");
        if (strlen(raw_mode) >= sizeof(mode)) return ST_BAD_ARG;
        for (size_t i = 0; i <= strlen(raw_mode); ++i) {
            mode[i] = (char)tolower((unsigned char)raw_mode[i]);
        }
        if (!srch_valid_sort(mode)) return ST_BAD_ARG;
    }
    int64_t limit_value = 10;
    status = lex_get_int(parsed, "limit", 10, &limit_value);
    if (status == ST_OK) status = lex_range(limit_value, 1, 100, &limit_value);
    if (status != ST_OK) return status;
    Link filtered[MAX_LINKS];
    Link selected[MAX_LINKS];
    int filtered_count = 0, selected_count = 0;
    srch_filter(links, count, color, min_size, filtered, &filtered_count);
    srch_select(filtered, filtered_count, mode, (int)limit_value, selected, &selected_count);
    printf("QUERY matched=%d returned=%d\n", filtered_count, selected_count);
    for (int i = 0; i < selected_count; ++i) {
        printf("CHAIN id=%s color=%d size=%d score=%" PRId64 " combo=%d\n",
               selected[i].id, selected[i].color, selected[i].size,
               selected[i].score, selected[i].combo);
    }
    return ST_OK;
}

static StatusCode handle_eval(Game *game, const Parsed *parsed) {
    StatusCode status = lex_no_args(parsed);
    if (status != ST_OK) return status;
    Board *board = NULL;
    status = ops_require(game, &board);
    if (status != ST_OK) return status;
    Link links[MAX_LINKS];
    int count = reg_snapshot(&game->registry, links);
    Stats stats = met_compute(links, count);
    char first[256], second[256];
    met_format_eval(board, &game->registry, &stats, first, second);
    printf("%s\n%s\n", first, second);
    return ST_OK;
}

static StatusCode handle_state(Game *game, const Parsed *parsed) {
    StatusCode status = lex_no_args(parsed);
    if (status != ST_OK) return status;
    Board *board = NULL;
    status = ops_require(game, &board);
    if (status != ST_OK) return status;
    char head[256];
    char rows[MAX_DIM][256];
    met_format_state(board, &game->registry, head, rows);
    printf("%s\n", head);
    for (int i = 0; i < board->rows; ++i) printf("%s\n", rows[i]);
    return ST_OK;
}

static StatusCode dispatch(Game *game, const Parsed *parsed, bool *stop) {
    *stop = false;
    if (strcmp(parsed->command, "EXIT") == 0 || strcmp(parsed->command, "QUIT") == 0) {
        StatusCode status = lex_no_args(parsed);
        if (status != ST_OK) return status;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(parsed->command, "INIT") == 0) return handle_init(game, parsed);
    if (strcmp(parsed->command, "LINK") == 0) return handle_link(game, parsed);
    if (strcmp(parsed->command, "UNDO") == 0) return handle_undo(game, parsed);
    if (strcmp(parsed->command, "QUERY") == 0) return handle_query(game, parsed);
    if (strcmp(parsed->command, "EVAL") == 0) return handle_eval(game, parsed);
    if (strcmp(parsed->command, "STATE") == 0) return handle_state(game, parsed);
    return ST_SYNTAX;
}

int main(void) {
    Game game;
    memset(&game, 0, sizeof(game));
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool blank = true;
        for (size_t i = 0; line[i] != '\0'; ++i) {
            if (!isspace((unsigned char)line[i])) blank = false;
        }
        if (blank) continue;
        line[strcspn(line, "\r\n")] = '\0';
        Parsed parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status == ST_OK) {
            bool stop = false;
            status = dispatch(&game, &parsed, &stop);
            if (status != ST_OK) {
                printf("ERR %s\n", st_name(status));
            } else if (stop) {
                break;
            }
        } else {
            printf("ERR %s\n", st_name(status));
        }
    }
    return 0;
}
