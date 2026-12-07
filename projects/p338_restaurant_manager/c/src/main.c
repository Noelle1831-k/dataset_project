#include "app.h"

static bool starts_with_err(const char *text) {
    return strncmp(text, "ERR", 3) == 0;
}

static bool dispatch_mutation(State *state, History *hist, const char *cmd, char **args, int argc, char *out) {
    void (*handler)(State *, char **, int, char *) = NULL;
    if (strcmp(cmd, "BUY") == 0) {
        handler = cmd_buy;
    } else if (strcmp(cmd, "DISH") == 0) {
        handler = cmd_dish;
    } else if (strcmp(cmd, "STAFF") == 0) {
        handler = cmd_staff;
    } else if (strcmp(cmd, "SERVE") == 0) {
        handler = cmd_serve;
    } else if (strcmp(cmd, "DROP") == 0) {
        handler = cmd_drop;
    }
    if (handler == NULL) {
        return false;
    }
    record_state(state, hist);
    handler(state, args, argc, out);
    if (starts_with_err(out)) {
        drop_state(hist);
    }
    return true;
}

int main(void) {
    static State state;
    static History hist;
    static char line[4096];
    char *tokens[16];
    char out[OUT_CAP];
    bool ready = false;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        const char *cmd = tokens[0];
        if (strcmp(cmd, "INIT") == 0) {
            if (handle_init(&state, &hist, tokens + 1, count - 1, out)) {
                ready = true;
            }
        } else if (!ready) {
            strcpy(out, "ERR NO_INIT");
        } else if (strcmp(cmd, "STEP") == 0) {
            record_state(&state, &hist);
            cmd_step(&state, out);
            if (starts_with_err(out)) {
                drop_state(&hist);
            }
        } else if (strcmp(cmd, "UNDO") == 0) {
            if (count == 1) {
                undo_steps(&state, &hist, 1, out);
            } else if (count != 2) {
                strcpy(out, "ERR SYNTAX");
            } else {
                int steps = 0;
                if (!parse_int(tokens[1], &steps)) {
                    strcpy(out, "ERR SYNTAX");
                } else if (steps < 1 || steps > MAX_HISTORY) {
                    strcpy(out, "ERR ARG");
                } else {
                    undo_steps(&state, &hist, steps, out);
                }
            }
        } else if (strcmp(cmd, "STATS") == 0) {
            if (count != 1) {
                strcpy(out, "ERR SYNTAX");
            } else {
                cmd_stats(&state, history_depth(&hist), out);
            }
        } else if (strcmp(cmd, "RANK") == 0) {
            cmd_rank(&state, tokens + 1, count - 1, out);
        } else if (!dispatch_mutation(&state, &hist, cmd, tokens + 1, count - 1, out)) {
            strcpy(out, "ERR SYNTAX");
        }
        printf("%s\n", out);
    }
    return 0;
}
