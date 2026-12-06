#include "app.h"

int dispatch(Store *store, char *tokens[], int count, OutBuf *out) {
    char name[MAX_ID_BUF];
    char *args[MAX_TOKENS];
    int argc = 0;
    int index = 0;
    if (count <= 0) {
        return 0;
    }
    uppercase_copy(tokens[0], name, sizeof(name));
    argc = count - 1;
    for (index = 0; index < argc; index += 1) {
        args[index] = tokens[index + 1];
    }
    if (strcmp(name, "CREATE") == 0) {
        handle_create(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "SET") == 0) {
        handle_set(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "FILTER") == 0) {
        handle_filter(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "PALETTE") == 0) {
        handle_palette(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "STATS") == 0) {
        handle_stats(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "RANK") == 0) {
        handle_rank(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "UNDO") == 0) {
        handle_undo(store, args, argc, out);
        return 0;
    }
    if (strcmp(name, "DEL") == 0) {
        handle_del(store, args, argc, out);
        return 0;
    }
    out_err(out, "UNKNOWN_CMD");
    return 0;
}

int run_stream(void) {
    static Store store;
    char line[1024];
    char *tokens[MAX_TOKENS];
    OutBuf out;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        int index = 0;
        if (count == 0) {
            continue;
        }
        if (streq_ci(tokens[0], "QUIT")) {
            break;
        }
        out_reset(&out);
        dispatch(&store, tokens, count, &out);
        for (index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
