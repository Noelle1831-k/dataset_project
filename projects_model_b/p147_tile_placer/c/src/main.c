#include "common.h"

static const char *const INIT_KEYS[] = {"rows", "cols", "players", "target"};
static const char *const INSPECT_KEYS[] = {"player", "row", "col"};

static const char *handle_init(Registry *reg, JournalLog *journal, const ParsedLine *line) {
    const char *error = NULL;
    int64_t rows;
    int64_t cols;
    int64_t players;
    int64_t target;
    error = lex_allow_only(line, INIT_KEYS, 4);
    if (error == NULL) {
        error = lex_require_keys(line, INIT_KEYS, 2);
    }
    if (error == NULL) {
        error = lex_decode_int(line, "rows", true, 0, &rows);
    }
    if (error == NULL) {
        error = lex_decode_int(line, "cols", true, 0, &cols);
    }
    if (error == NULL) {
        error = lex_decode_int(line, "players", false, 2, &players);
    }
    if (error == NULL) {
        error = lex_decode_int(line, "target", false, 0, &target);
    }
    if (error == NULL) {
        error = lex_in_range(rows, MIN_SIDE, MAX_SIDE);
    }
    if (error == NULL) {
        error = lex_in_range(cols, MIN_SIDE, MAX_SIDE);
    }
    if (error == NULL) {
        error = lex_in_range(players, 1, MAX_PLAYERS);
    }
    if (error == NULL) {
        error = lex_in_range(target, 0, MAX_TARGET);
    }
    if (error != NULL) {
        return error;
    }
    reg_init(reg, (int)rows, (int)cols, (int)players, target);
    jrn_clear(journal);
    printf("OK INIT rows=%" PRId64 " cols=%" PRId64 " players=%" PRId64
           " target=%" PRId64 "\n", rows, cols, players, target);
    return NULL;
}

static const char *handle_place(Registry *reg, JournalLog *journal, const ParsedLine *line) {
    PlaceResult result;
    const char *error = ops_place(reg, journal, line, &result);
    if (error != NULL) {
        return error;
    }
    printf("OK PLACE player=%d tile=%s row=%d col=%d points=%" PRId64
           " score=%" PRId64 " turn=%d filled=%d\n",
           result.placement.player, DOM_TILES[result.placement.tile],
           result.placement.row, result.placement.col, result.placement.points,
           result.score, result.turn, result.filled);
    return NULL;
}

static const char *handle_remove(Registry *reg, JournalLog *journal, const ParsedLine *line) {
    RemoveResult result;
    const char *error = ops_remove(reg, journal, line, &result);
    if (error != NULL) {
        return error;
    }
    printf("OK REMOVE tile=%s row=%d col=%d points=%" PRId64
           " player=%d score=%" PRId64 " filled=%d\n",
           DOM_TILES[result.placement.tile], result.placement.row,
           result.placement.col, result.placement.points, result.placement.player,
           result.score, result.filled);
    return NULL;
}

static const char *handle_rollback(Registry *reg, JournalLog *journal, const ParsedLine *line) {
    int64_t steps;
    int64_t entries;
    const char *error = ops_rollback(reg, journal, line, &steps, &entries);
    if (error != NULL) {
        return error;
    }
    printf("OK ROLLBACK steps=%" PRId64 " entries=%" PRId64 "\n", steps, entries);
    return NULL;
}

static const char *handle_leaderboard(Registry *reg, const ParsedLine *line) {
    int order[MAX_PLAYERS];
    int count;
    int index;
    const char *error = NULL;
    reg_ensure(reg, &error);
    if (error != NULL) {
        return error;
    }
    error = lex_allow_only(line, NULL, 0);
    if (error != NULL) {
        return error;
    }
    count = srch_ranking(reg, order, MAX_PLAYERS);
    printf("LEADERBOARD players=%d\n", count);
    for (index = 0; index < count; ++index) {
        const PlayerState *state = &reg->players[order[index] - 1];
        printf("RANK %d player=%d score=%" PRId64 " placements=%d best=%" PRId64 "\n",
               index + 1, state->pid, state->score, state->placements, state->best);
    }
    return NULL;
}

static const char *handle_inspect(Registry *reg, const ParsedLine *line) {
    const char *error = NULL;
    char buffer[256];
    bool has_player;
    bool has_row;
    bool has_col;
    reg_ensure(reg, &error);
    if (error != NULL) {
        return error;
    }
    error = lex_allow_only(line, INSPECT_KEYS, 3);
    if (error != NULL) {
        return error;
    }
    has_player = lex_has(line, "player") == NULL;
    has_row = lex_has(line, "row") == NULL;
    has_col = lex_has(line, "col") == NULL;
    if (has_player) {
        int64_t pid;
        if (has_row || has_col) {
            return "ARG";
        }
        error = lex_decode_int(line, "player", true, 0, &pid);
        if (error == NULL) {
            error = lex_in_range(pid, 1, reg->player_count);
        }
        if (error != NULL) {
            return error;
        }
        met_format_player(reg, (int)pid, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        return NULL;
    }
    if (has_row || has_col) {
        int64_t row;
        int64_t col;
        Cell *slot;
        error = lex_require_keys(line, (const char *const[]){"row", "col"}, 2);
        if (error != NULL) {
            return error;
        }
        error = lex_decode_int(line, "row", true, 0, &row);
        if (error == NULL) {
            error = lex_decode_int(line, "col", true, 0, &col);
        }
        if (error == NULL) {
            error = lex_in_range(row, 0, reg->rows - 1);
        }
        if (error == NULL) {
            error = lex_in_range(col, 0, reg->cols - 1);
        }
        if (error != NULL) {
            return error;
        }
        slot = reg_cell(reg, (int)row, (int)col);
        if (slot->occupied) {
            srch_render_cell(&slot->placement, buffer, sizeof(buffer));
        } else {
            snprintf(buffer, sizeof(buffer),
                     "CELL row=%" PRId64 " col=%" PRId64
                     " tile=NONE player=0 points=0", row, col);
        }
        printf("%s\n", buffer);
        return NULL;
    }
    {
        Placement seen[MAX_ROWS * MAX_COLS];
        int count;
        int index;
        met_format_board(reg, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        met_format_metrics(reg, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        count = srch_occupied(reg, seen, MAX_ROWS * MAX_COLS);
        for (index = 0; index < count; ++index) {
            if (srch_render_cell(&seen[index], buffer, sizeof(buffer))) {
                printf("%s\n", buffer);
            }
        }
    }
    return NULL;
}

static const char *dispatch(Registry *reg, JournalLog *journal, const ParsedLine *line) {
    if (strcmp(line->command, "INIT") == 0) {
        return handle_init(reg, journal, line);
    }
    if (strcmp(line->command, "PLACE") == 0) {
        return handle_place(reg, journal, line);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return handle_remove(reg, journal, line);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return handle_rollback(reg, journal, line);
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        return handle_leaderboard(reg, line);
    }
    if (strcmp(line->command, "INSPECT") == 0) {
        return handle_inspect(reg, line);
    }
    return "CMD";
}

int main(void) {
    Registry reg;
    JournalLog journal;
    char input[MAX_LINE];
    memset(&reg, 0, sizeof(reg));
    if (!jrn_init(&journal)) {
        printf("ERR ARG\n");
        return 0;
    }
    while (fgets(input, sizeof(input), stdin) != NULL) {
        ParsedLine line;
        const char *error;
        if (strspn(input, " \t\r\n") == strlen(input)) {
            continue;
        }
        error = lex_parse_line(input, &line);
        if (error != NULL) {
            printf("ERR %s\n", error);
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        error = dispatch(&reg, &journal, &line);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    jrn_destroy(&journal);
    return 0;
}
