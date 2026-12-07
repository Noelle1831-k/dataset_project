#include "app.h"

static void dispatch(Store *store, History *history, int argc, char **argv,
                     char *out, int cap) {
    if (mutate(store, history, argc, argv, out, cap)) { return; }
    if (strcmp(argv[0], "LIST") == 0) {
        list_records(store, argc, argv, out, cap);
        return;
    }
    if (strcmp(argv[0], "TOP") == 0) {
        top_records(store, argc, argv, out, cap);
        return;
    }
    if (strcmp(argv[0], "PARTY") == 0) {
        best_party(store, argc, argv, out, cap);
        return;
    }
    if (strcmp(argv[0], "STATS") == 0) {
        if (argc != 1) { snprintf(out, (size_t)cap, "ERR SYNTAX"); }
        else { stats_line(store, out, cap); }
        return;
    }
    snprintf(out, (size_t)cap, "ERR CMD");
}

int main(void) {
    Store store;
    History history;
    store.count = 0;
    history.count = 0;
    char line[1024];
    char *tokens[20];
    char out[8192];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int argc = split_tokens(line, tokens, 19);
        if (argc == 0) { continue; }
        if (strcmp(tokens[0], "QUIT") == 0) { break; }
        dispatch(&store, &history, argc, tokens, out, (int)sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
