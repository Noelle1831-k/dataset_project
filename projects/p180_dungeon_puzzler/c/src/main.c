#include "app.h"

static void dispatch(Store *store, History *hist, char **tok, int ntok) {
    if (ci_equal(tok[0], "INIT")) {
        do_init(store, hist, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "ADD")) {
        do_add(store, hist, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "HINT")) {
        do_hint(store, hist, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "SOLVE")) {
        do_solve(store, hist, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "MOVE")) {
        do_move(store, hist, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "QUERY")) {
        do_query(store, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "RANK")) {
        do_rank(store, tok, ntok);
        return;
    }
    if (ci_equal(tok[0], "UNDO")) {
        if (!store->ready) {
            printf("ERR INIT\n");
            return;
        }
        if (!tok_arity(tok, ntok, 1)) {
            printf("ERR ARG\n");
            return;
        }
        do_undo(store, hist);
        return;
    }
    if (ci_equal(tok[0], "STATS")) {
        if (!store->ready) {
            printf("ERR INIT\n");
            return;
        }
        do_stats(store);
        return;
    }
    if (ci_equal(tok[0], "STATE")) {
        if (!store->ready) {
            printf("ERR INIT\n");
            return;
        }
        do_state(store, hist);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store store;
    static History hist;
    char line[2048];
    char *tok[TOKEN_LIMIT];
    store_init(&store);
    hist.size = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = split_tokens(line, tok, TOKEN_LIMIT);
        if (ntok == 0) {
            continue;
        }
        if (tok[0][0] == '#') {
            continue;
        }
        if (ci_equal(tok[0], "QUIT")) {
            break;
        }
        dispatch(&store, &hist, tok, ntok);
    }
    history_clear(&hist);
    return 0;
}
