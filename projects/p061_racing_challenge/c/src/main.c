#include "app.h"

/* Command router and stdin-to-stdout execution loop. */

static void dispatch(Garage *garage, const Tokens *tokens, Buffer *out) {
    const char *name = tokens->items[0];
    if (strcmp(name, "INIT") == 0) {
        do_init(garage, tokens, out);
    } else if (strcmp(name, "ADD") == 0) {
        do_add(garage, tokens, out);
    } else if (strcmp(name, "TUNE") == 0) {
        do_tune(garage, tokens, out);
    } else if (strcmp(name, "BOOST") == 0) {
        do_boost(garage, tokens, out);
    } else if (strcmp(name, "RUN") == 0) {
        do_run(garage, tokens, out);
    } else if (strcmp(name, "DROP") == 0) {
        do_drop(garage, tokens, out);
    } else if (strcmp(name, "UNDO") == 0) {
        if (tokens->count != 1) {
            buf_add(out, "ERR SYNTAX");
        } else {
            history_undo(garage, out);
        }
    } else if (strcmp(name, "QUERY") == 0) {
        do_query(garage, tokens, out);
    } else if (strcmp(name, "RANK") == 0) {
        do_rank(garage, tokens, out);
    } else if (strcmp(name, "STATS") == 0) {
        do_stats(garage, tokens, out);
    } else {
        buf_add(out, "ERR UNKNOWN");
    }
}

int main(void) {
    Garage garage;
    store_init(&garage);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        Buffer out;
        buf_reset(&out);
        dispatch(&garage, &tokens, &out);
        printf("%s\n", out.text);
    }
    return 0;
}
