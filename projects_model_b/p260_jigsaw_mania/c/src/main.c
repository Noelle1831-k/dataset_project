#include "common.h"

static void report(StatusCode code) {
    if (code != ST_OK) {
        met_error(code);
    }
}

static void do_register(Registry *reg, Journal *journal, char *tokens[], int count) {
    char id[MAX_ID + 1];
    int64_t difficulty;
    int64_t pieces;
    StatusCode code;
    if (count != 4) {
        met_error(ST_SYNTAX);
        return;
    }
    code = lex_parse_id(tokens[1], id);
    if (code == ST_OK) code = lex_parse_u64(tokens[2], 1, 5, &difficulty);
    if (code == ST_OK) code = lex_parse_u64(tokens[3], 4, 1000, &pieces);
    if (code == ST_OK) code = ops_register(reg, journal, id, (int)difficulty, pieces);
    if (code != ST_OK) {
        report(code);
        return;
    }
    printf("OK REGISTER id=%s pieces=%" PRId64 " difficulty=%d\n",
           id, pieces, (int)difficulty);
}

static void do_update(Registry *reg, Journal *journal, char *tokens[], int count) {
    char id[MAX_ID + 1];
    UpdateSpec spec;
    Board *board;
    char line[512];
    int completed = 0;
    StatusCode code;
    if (count < 3) {
        met_error(ST_SYNTAX);
        return;
    }
    code = lex_parse_id(tokens[1], id);
    if (code == ST_OK) code = lex_decode_update(tokens + 2, count - 2, &spec);
    if (code == ST_OK) code = ops_update(reg, journal, id, &spec, &completed);
    if (code != ST_OK) {
        report(code);
        return;
    }
    board = reg_get(reg, id);
    met_render_board(board, line, sizeof(line));
    printf("%s\n", line);
    if (completed) { printf("ALERT id=%s code=COMPLETE\n", id); }
}

static void do_remove(Registry *reg, Journal *journal, char *tokens[], int count) {
    char id[MAX_ID + 1];
    StatusCode code;
    if (count != 2) {
        met_error(ST_SYNTAX);
        return;
    }
    code = lex_parse_id(tokens[1], id);
    if (code == ST_OK) code = ops_remove(reg, journal, id);
    if (code != ST_OK) {
        report(code);
        return;
    }
    printf("OK REMOVE id=%s\n", id);
}

static void do_rollback(Registry *reg, Journal *journal, char *tokens[], int count) {
    int64_t steps;
    StatusCode code;
    if (count != 2) {
        met_error(ST_SYNTAX);
        return;
    }
    code = lex_parse_u64(tokens[1], 1, 1000000, &steps);
    if (code == ST_OK) code = ops_rollback(reg, journal, steps);
    if (code != ST_OK) {
        report(code);
        return;
    }
    printf("OK ROLLBACK steps=%" PRId64 "\n", steps);
}

static void do_filter(Registry *reg, char *tokens[], int count) {
    FilterSpec filter;
    Board *boards[MAX_BOARDS];
    StatusCode code = lex_decode_filter(tokens + 1, count - 1, &filter);
    int selected;
    if (code != ST_OK) {
        report(code);
        return;
    }
    selected = srch_filter(reg, &filter, boards, MAX_BOARDS);
    met_filter(boards, selected);
}

static void do_leaderboard(Registry *reg, char *tokens[], int count) {
    int64_t top = 10;
    StatusCode code = ST_OK;
    Board *boards[MAX_BOARDS];
    int selected;
    if (count > 2) {
        met_error(ST_SYNTAX);
        return;
    }
    if (count == 2) { code = lex_decode_top(tokens + 1, 1, &top); }
    if (code != ST_OK) {
        report(code);
        return;
    }
    selected = srch_leaderboard(reg, top, boards, MAX_BOARDS);
    met_leaderboard(boards, selected);
}

int main(void) {
    char text[MAX_LINE];
    char *tokens[MAX_TOKENS];
    Registry reg;
    Journal journal;
    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(text, sizeof(text), stdin) != NULL) {
        int count = lex_split(text, tokens, MAX_TOKENS);
        if (count == 0) { continue; }
        if (count > MAX_TOKENS) {
            met_error(ST_SYNTAX);
            continue;
        }
        lex_upper(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                met_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        if (strcmp(tokens[0], "REGISTER") == 0) {
            do_register(&reg, &journal, tokens, count);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            do_update(&reg, &journal, tokens, count);
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            do_remove(&reg, &journal, tokens, count);
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            do_rollback(&reg, &journal, tokens, count);
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            do_filter(&reg, tokens, count);
        } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
            do_leaderboard(&reg, tokens, count);
        } else {
            met_error(ST_UNKNOWN);
        }
    }
    jrn_free(&journal);
    return 0;
}
