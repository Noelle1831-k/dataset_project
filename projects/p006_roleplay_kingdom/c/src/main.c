#include "app.h"

static void append_line(char *out, size_t *used, const char *text) {
    if (*used >= OUT_MAX) {
        return;
    }
    int written = snprintf(out + *used, (size_t)(OUT_MAX - (int)*used), "%s\n", text);
    if (written > 0) {
        *used += (size_t)written;
    }
}

static void report_state(const State *state, char *out) {
    snprintf(out, OUT_MAX,
             "STATE %lld %lld %lld %lld %lld %lld %d %lld %lld %lld",
             state->turn, state->gold, state->food, state->wood, state->stone,
             state->army, structure_count(state), state->wins,
             state->territories, prestige(state));
}

static void report_query(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    char kind[KIND_MAX + 1];
    long long floor = 0;
    const char *code = parse_filter(tokens, nargs, kind, &floor);
    if (code[0] != '\0') {
        strcpy(out, code);
        return;
    }
    Structure rows[MAX_STRUCTURES];
    int count = select_structures(state, kind, floor, rows);
    size_t used = 0;
    out[0] = '\0';
    for (int index = 0; index < count; index += 1) {
        char line[OUT_MAX];
        build_row(&rows[index], state->turn, line);
        append_line(out, &used, line);
    }
    char summary[64];
    snprintf(summary, sizeof(summary), "COUNT %d", count);
    append_line(out, &used, summary);
    if (used > 0 && out[used - 1] == '\n') {
        out[used - 1] = '\0';
    }
}

static void report(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs == 0) {
        strcpy(out, "ERR SUBCOMMAND");
        return;
    }
    const char *sub = tokens[0];
    char (*rest)[TOKEN_MAX] = tokens + 1;
    int count = nargs - 1;
    if (strcmp(sub, "STATE") == 0) {
        if (count != 0) {
            strcpy(out, "ERR ARGS");
            return;
        }
        report_state(state, out);
        return;
    }
    if (strcmp(sub, "TOP") == 0) {
        if (count != 1) {
            strcpy(out, "ERR ARGS");
            return;
        }
        long long limit = 0;
        const char *code = parse_int_code(rest[0], 1, 256, &limit);
        if (code[0] != '\0') {
            strcpy(out, code);
            return;
        }
        render_ranking(state, limit, out);
        return;
    }
    if (strcmp(sub, "QUERY") == 0) {
        report_query(state, rest, count, out);
        return;
    }
    if (strcmp(sub, "STATS") == 0) {
        if (count != 0) {
            strcpy(out, "ERR ARGS");
            return;
        }
        summarize_state(state, out);
        return;
    }
    strcpy(out, "ERR SUBCOMMAND");
}

static void handle(State *state, History *journal, char tokens[][TOKEN_MAX],
                   int count, char *out) {
    const char *verb = tokens[0];
    char (*args)[TOKEN_MAX] = tokens + 1;
    int nargs = count - 1;
    if (strcmp(verb, "INIT") == 0) {
        history_clear(journal);
        do_init(state, args, nargs, out);
        return;
    }
    if (!state->initialized) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    bool journaled = strcmp(verb, "BUILD") == 0 || strcmp(verb, "RECRUIT") == 0 ||
                     strcmp(verb, "RAID") == 0 || strcmp(verb, "TICK") == 0;
    if (journaled) {
        history_push(journal, state);
        if (strcmp(verb, "BUILD") == 0) {
            do_build(state, args, nargs, out);
        } else if (strcmp(verb, "RECRUIT") == 0) {
            do_recruit(state, args, nargs, out);
        } else if (strcmp(verb, "RAID") == 0) {
            do_raid(state, args, nargs, out);
        } else {
            do_tick(state, args, nargs, out);
        }
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (nargs != 0) {
            strcpy(out, "ERR ARGS");
            return;
        }
        if (!history_undo(journal, state)) {
            strcpy(out, "ERR NO_HISTORY");
            return;
        }
        snprintf(out, OUT_MAX, "OK UNDO %lld", state->turn);
        return;
    }
    if (strcmp(verb, "REPORT") == 0) {
        report(state, args, nargs, out);
        return;
    }
    strcpy(out, "ERR UNKNOWN_COMMAND");
}

static int run(FILE *stream) {
    State state;
    memset(&state, 0, sizeof(state));
    History journal;
    journal.count = 0;
    journal.frames = calloc(HISTORY_LIMIT, sizeof(Frame));
    if (journal.frames == NULL) {
        return 0;
    }
    char line[1024];
    for (;;) {
        if (fgets(line, sizeof(line), stream) == NULL) {
            break;
        }
        if (is_blank(line)) {
            continue;
        }
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char out[OUT_MAX];
        out[0] = '\0';
        handle(&state, &journal, tokens, count, out);
        printf("%s\n", out);
    }
    free(journal.frames);
    return 0;
}

int main(void) {
    return run(stdin);
}
