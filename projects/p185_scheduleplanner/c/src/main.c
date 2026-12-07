#include "app.h"

static const char *dispatch(Store *state, const char *line, bool *active) {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    const char *args[MAX_TOKENS];
    Task rows[MAX_TASKS];
    char buf[256];
    const char *word = NULL;
    int count = 0;
    int argc = 0;
    int n = 0;
    int i = 0;
    long long limit = 0;
    count = tokenize_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
        return NULL;
    }
    word = tokens[0];
    for (i = 1; i < count; i += 1) {
        args[argc] = tokens[i];
        argc += 1;
    }
    if (strcmp(word, "QUIT") == 0) {
        if (argc != 0) {
            return "BAD_ARGS";
        }
        *active = false;
        return NULL;
    }
    if (strcmp(word, "ADD") == 0) {
        return do_add(state, args, argc);
    }
    if (strcmp(word, "UPD") == 0) {
        return do_upd(state, args, argc);
    }
    if (strcmp(word, "DEL") == 0) {
        return do_del(state, args, argc);
    }
    if (strcmp(word, "PLAN") == 0) {
        return do_plan(state, args, argc);
    }
    if (strcmp(word, "DONE") == 0) {
        return do_done(state, args, argc);
    }
    if (strcmp(word, "UNDO") == 0) {
        if (argc != 0) {
            return "BAD_ARGS";
        }
        return undo(state);
    }
    if (strcmp(word, "LIST") == 0) {
        if (argc != 0) {
            return "BAD_ARGS";
        }
        n = collect_sorted(state, rows, MAX_TASKS);
        printf("LIST %d\n", n);
        for (i = 0; i < n; i += 1) {
            format_task(&rows[i], buf, sizeof(buf));
            printf("%s\n", buf);
        }
        return NULL;
    }
    if (strcmp(word, "RANK") == 0) {
        if (argc != 1) {
            return "BAD_ARGS";
        }
        if (!parse_int(args[0], &limit)) {
            return "BAD_ARGS";
        }
        if (!in_range(limit, 1, 1000)) {
            return "BAD_ARGS";
        }
        n = ranked_tasks(state, limit, rows, MAX_TASKS);
        printf("RANK %d\n", n);
        for (i = 0; i < n; i += 1) {
            printf("%d %s %lld\n", i + 1, rows[i].id, score_task(&rows[i]));
        }
        return NULL;
    }
    if (strcmp(word, "STATS") == 0) {
        if (argc != 0) {
            return "BAD_ARGS";
        }
        stats_line(state, buf, sizeof(buf));
        printf("%s\n", buf);
        return NULL;
    }
    return "UNKNOWN";
}

int main(void) {
    Store *state = store_new();
    bool active = true;
    char line[4096];
    if (state == NULL) {
        return 0;
    }
    while (active && fgets(line, sizeof(line), stdin) != NULL) {
        const char *code = dispatch(state, line, &active);
        if (code != NULL) {
            printf("ERR %s\n", code);
        }
        if (active && history_depth(state) > MAX_HISTORY) {
            clear_history(state);
        }
    }
    store_free(state);
    return 0;
}
