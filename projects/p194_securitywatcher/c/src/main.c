#include "app.h"

#define LINE_CAP 1024

void dispatch(Store *store, History *history, const Tokens *tokens,
              OutBuf *out) {
    char *args[MAX_ARGS];
    char line[OUT_CAP];
    int argc = tokens->argc;
    for (int i = 0; i < argc && i < MAX_ARGS; i += 1) {
        args[i] = (char *)tokens->args[i];
    }
    if (strcmp(tokens->cmd, "ADD") == 0) {
        do_add(store, history, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "OBSERVE") == 0) {
        do_observe(store, history, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "QUARANTINE") == 0) {
        do_quarantine(store, history, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "PURGE") == 0) {
        do_purge(store, history, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "UNDO") == 0) {
        if (argc != 0) {
            out_push(out, "ERR ARGS");
            return;
        }
        const char *action = history_undo(store, history);
        if (action == NULL) {
            out_push(out, "ERR NOHIST");
            return;
        }
        snprintf(line, OUT_CAP, "OK UNDO %s", action);
        out_push(out, line);
        return;
    }
    if (strcmp(tokens->cmd, "LIST") == 0) {
        do_list(store, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "TOP") == 0) {
        do_top(store, args, argc, out);
        return;
    }
    if (strcmp(tokens->cmd, "HEALTH") == 0) {
        do_health(store, args, argc, out);
        return;
    }
    out_push(out, "ERR UNKNOWN");
}

int main(void) {
    static Store store;
    static History history;
    static OutBuf out;
    static char text[LINE_CAP];
    store_init(&store);
    history_init(&history);
    while (fgets(text, LINE_CAP, stdin) != NULL) {
        Tokens tokens;
        if (!tokenize_line(text, &tokens)) {
            continue;
        }
        if (strcmp(tokens.cmd, "QUIT") == 0) {
            break;
        }
        out.count = 0;
        dispatch(&store, &history, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
