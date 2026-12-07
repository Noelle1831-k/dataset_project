#include "app.h"

static int is_mutator(const char *cmd) {
    return strcmp(cmd, "INIT") == 0 || strcmp(cmd, "ADD") == 0 ||
           strcmp(cmd, "DEL") == 0 || strcmp(cmd, "RUN") == 0;
}

static int dispatch(Store *store, History *history, const Tokens *tokens, Out *out) {
    const char *cmd = tokens->word[0];
    if (strcmp(cmd, "INIT") == 0) {
        return do_init(store, tokens, out);
    }
    if (strcmp(cmd, "ADD") == 0) {
        return do_add(store, tokens, out);
    }
    if (strcmp(cmd, "DEL") == 0) {
        return do_del(store, tokens, out);
    }
    if (strcmp(cmd, "RUN") == 0) {
        return do_run(store, tokens, out);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return do_undo(store, history, tokens, out);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return do_query(store, tokens, out);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return do_rank(store, tokens, out);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return do_stats(store, tokens, out);
    }
    out_reset(out);
    out_line(out, ERR_CMD);
    return 0;
}

int main(void) {
    Store store;
    History history;
    Tokens tokens;
    Out out;
    char line[512];
    int i = 0;
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.word[0], "QUIT") == 0) {
            break;
        }
        int mutating = is_mutator(tokens.word[0]);
        if (mutating) {
            history_push(&history, &store);
        }
        int changed = dispatch(&store, &history, &tokens, &out);
        if (mutating && !changed) {
            history_drop(&history);
        }
        for (i = 0; i < out.count; i += 1) {
            printf("%s\n", out.line[i]);
        }
    }
    return 0;
}
