#include "common.h"

static const char *status_token(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_MISSING_ARG: return "MISSING_ARG";
        case ST_BAD_TYPE: return "BAD_TYPE";
        case ST_RANGE: return "RANGE";
        case ST_BAD_ID: return "BAD_ID";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_LEVEL: return "NO_LEVEL";
        case ST_BAD_CELL: return "BAD_CELL";
        case ST_OCCUPIED: return "OCCUPIED";
        case ST_FULL: return "FULL";
        case ST_STATE: return "STATE";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        default: return "BAD_ARG";
    }
}

static void emit(StatusCode code, const char *line) {
    if (code != ST_OK) {
        printf("ERR %s\n", status_token(code));
    } else {
        printf("%s\n", line);
    }
}

static void emit_lines(StatusCode code, char lines[][OUT_MAX], int count) {
    if (code != ST_OK) {
        printf("ERR %s\n", status_token(code));
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%s\n", lines[i]);
    }
}

static bool is_stop(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0 ||
           strcmp(command, "EOF") == 0;
}

static StatusCode mutate(Registry *reg, const Pair *pairs, int npairs,
                         char *line, size_t line_size, const char *command) {
    if (strcmp(command, "WALL") == 0) {
        return ops_wall(reg, pairs, npairs, line, line_size);
    }
    if (strcmp(command, "PLACE") == 0) {
        return ops_place(reg, pairs, npairs, line, line_size);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, pairs, npairs, line, line_size);
    }
    if (strcmp(command, "ROTATE") == 0) {
        return ops_rotate(reg, pairs, npairs, line, line_size);
    }
    return ops_step(reg, pairs, npairs, line, line_size);
}

static void dispatch(Registry *reg, Journal *journal, const char *command,
                     const Pair *pairs, int npairs) {
    char line[OUT_MAX];
    char rows[MAX_ARROWS + 2][OUT_MAX];
    int row_count = 0;
    Snapshot snap;
    if (strcmp(command, "INIT") == 0) {
        reg_capture(reg, &snap);
        jrn_push(journal, &snap);
        StatusCode code = ops_init(reg, pairs, npairs, line, sizeof(line));
        if (code != ST_OK) {
            Snapshot ignored;
            jrn_pop(journal, &ignored);
            emit(code, NULL);
            return;
        }
        jrn_clear(journal);
        emit(code, line);
        return;
    }
    if (strcmp(command, "WALL") == 0 || strcmp(command, "PLACE") == 0 ||
        strcmp(command, "REMOVE") == 0 || strcmp(command, "ROTATE") == 0 ||
        strcmp(command, "STEP") == 0) {
        reg_capture(reg, &snap);
        jrn_push(journal, &snap);
        StatusCode code = mutate(reg, pairs, npairs, line, sizeof(line), command);
        if (code != ST_OK) {
            Snapshot ignored;
            jrn_pop(journal, &ignored);
            emit(code, NULL);
            return;
        }
        emit(code, line);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        StatusCode code = ops_undo(reg, journal, pairs, npairs, line, sizeof(line));
        emit(code, line);
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        met_state(reg, line, sizeof(line));
        emit(ST_OK, line);
        return;
    }
    if (strcmp(command, "EVAL") == 0) {
        if (!reg->active) {
            emit(ST_NO_LEVEL, NULL);
        } else {
            met_eval(reg, line, sizeof(line));
            emit(ST_OK, line);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!reg->active) {
            emit(ST_NO_LEVEL, NULL);
        } else {
            met_stats(reg, line, sizeof(line));
            emit(ST_OK, line);
        }
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        StatusCode code = srch_query(reg, pairs, npairs, rows, &row_count,
                                     MAX_ARROWS + 2);
        emit_lines(code, rows, row_count);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        StatusCode code = srch_rank(reg, pairs, npairs, rows, &row_count,
                                    MAX_ARROWS + 2);
        emit_lines(code, rows, row_count);
        return;
    }
    emit(ST_UNKNOWN_CMD, NULL);
}

int main(void) {
    Registry reg;
    Journal journal;
    memset(&reg, 0, sizeof(reg));
    jrn_clear(&journal);
    char raw[LINE_MAX_LEN];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine lex;
        lex_tokenize(raw, &lex);
        if (lex.count == 0 || lex_is_comment(&lex)) {
            continue;
        }
        Pair pairs[MAX_TOKENS];
        int npairs = 0;
        char command[TOKEN_MAX];
        if (!lex_split_pairs(&lex, pairs, &npairs, command, sizeof(command))) {
            emit(ST_BAD_ARG, NULL);
            continue;
        }
        if (is_stop(command)) {
            break;
        }
        dispatch(&reg, &journal, command, pairs, npairs);
    }
    return 0;
}
