#include "app.h"

#define OUT_CAP (1 << 20)
#define LINE_CAP 4096

static const char *COMMANDS[] = {"ADD", "DEL", "MOVE", "STYLE", "GROUP",
                                 "ALIGN", "LIST", "RANK", "STATS", "UNDO"};

static int is_command(const char *cmd) {
    size_t idx = 0;
    size_t total = sizeof(COMMANDS) / sizeof(COMMANDS[0]);
    while (idx < total) {
        if (strcmp(cmd, COMMANDS[idx]) == 0) {
            return 1;
        }
        idx += 1;
    }
    return 0;
}

static void dispatch(State *st, const TokenList *line, char *out, size_t cap) {
    const char *cmd = line->items[0];
    TokenList args;
    out[0] = '\0';
    tokens_slice(line, 1, &args);
    if (!is_command(cmd)) {
        snprintf(out, cap, "ERR CMD");
        return;
    }
    if (strcmp(cmd, "ADD") == 0) {
        op_add(st, &args, out, cap);
    } else if (strcmp(cmd, "DEL") == 0) {
        op_del(st, &args, out, cap);
    } else if (strcmp(cmd, "MOVE") == 0) {
        op_move(st, &args, out, cap);
    } else if (strcmp(cmd, "STYLE") == 0) {
        op_style(st, &args, out, cap);
    } else if (strcmp(cmd, "GROUP") == 0) {
        op_group(st, &args, out, cap);
    } else if (strcmp(cmd, "ALIGN") == 0) {
        op_align(st, &args, out, cap);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, &args, out, cap);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(st, &args, out, cap);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, &args, out, cap);
    } else {
        if (args.count != 0) {
            snprintf(out, cap, "ERR SYNTAX");
        } else {
            long long remaining = history_undo(st);
            if (remaining < 0) {
                snprintf(out, cap, "ERR NO_UNDO");
            } else {
                snprintf(out, cap, "OK UNDO %lld", remaining);
            }
        }
    }
}

int main(void) {
    State state;
    char line[LINE_CAP];
    char *out = (char *)malloc(OUT_CAP);
    if (out == NULL) {
        return 0;
    }
    state_init(&state);
    while (fgets(line, LINE_CAP, stdin) != NULL) {
        TokenList tokens;
        if (!tokenize_line(line, &tokens)) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, &tokens, out, OUT_CAP);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    free(out);
    state_free(&state);
    return 0;
}
