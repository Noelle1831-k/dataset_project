#include "app.h"

void dispatch_command(Store *store, History *hist, const Tokens *tokens,
                             Lines *out) {
    const char *name = tokens->items[0];
    Tokens args;
    tokens_tail(tokens, &args);
    if (strcmp(name, "ADD") == 0) {
        cmd_add(store, hist, &args, out);
    } else if (strcmp(name, "UPDATE") == 0) {
        cmd_update(store, hist, &args, out);
    } else if (strcmp(name, "DEL") == 0) {
        cmd_del(store, hist, &args, out);
    } else if (strcmp(name, "CAP") == 0) {
        cmd_cap(store, hist, &args, out);
    } else if (strcmp(name, "UNDO") == 0) {
        cmd_undo(store, hist, &args, out);
    } else if (strcmp(name, "GET") == 0) {
        cmd_get(store, &args, out);
    } else if (strcmp(name, "LIST") == 0) {
        cmd_list(store, &args, out);
    } else if (strcmp(name, "TOP") == 0) {
        cmd_top(store, &args, out);
    } else if (strcmp(name, "STATS") == 0) {
        cmd_stats(store, &args, out);
    } else if (strcmp(name, "EXT") == 0) {
        cmd_ext(store, &args, out);
    } else if (strcmp(name, "HELP") == 0) {
        lines_push(out, "OK ADD UPDATE DEL UNDO GET LIST TOP STATS EXT CAP QUIT");
    } else {
        lines_push(out, "ERR BAD_CMD");
    }
}

int run_stream(void) {
    Store store;
    History hist;
    char buffer[4096];
    store_init(&store);
    history_init(&hist);
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        Tokens tokens;
        tokens_split(buffer, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        Lines out;
        lines_init(&out);
        dispatch_command(&store, &hist, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            fputs(out.items[i], stdout);
            fputc('\n', stdout);
        }
        lines_free(&out);
    }
    store_free(&store);
    history_free(&hist);
    return 0;
}

int main(void) {
    return run_stream();
}
