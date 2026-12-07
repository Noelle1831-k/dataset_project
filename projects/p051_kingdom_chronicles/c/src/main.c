#include "app.h"

void handle(Store *store, History *hist, const Tokens *tokens, Lines *out) {
    char verb[MAX_TOKEN];
    keyword(tokens->items[0], verb, MAX_TOKEN);
    if (strcmp(verb, "init") == 0) {
        cmd_init(store, hist, tokens, out);
    } else if (strcmp(verb, "build") == 0) {
        cmd_build(store, hist, tokens, out);
    } else if (strcmp(verb, "research") == 0) {
        cmd_research(store, hist, tokens, out);
    } else if (strcmp(verb, "recruit") == 0) {
        cmd_recruit(store, hist, tokens, out);
    } else if (strcmp(verb, "attack") == 0) {
        cmd_attack(store, hist, tokens, out);
    } else if (strcmp(verb, "tick") == 0) {
        cmd_tick(store, hist, tokens, out);
    } else if (strcmp(verb, "undo") == 0) {
        cmd_undo(store, hist, tokens, out);
    } else if (strcmp(verb, "query") == 0) {
        dispatch_query(store, tokens, out);
    } else {
        lines_push_err(out, "UNKNOWN_CMD");
    }
}

int main(void) {
    Store store;
    History hist;
    memset(&store, 0, sizeof(store));
    memset(&hist, 0, sizeof(hist));
    char line[MAX_LINE];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (tokenize(line, &tokens) == 0) {
            continue;
        }
        char verb[MAX_TOKEN];
        keyword(tokens.items[0], verb, MAX_TOKEN);
        if (strcmp(verb, "quit") == 0) {
            break;
        }
        Lines out;
        lines_init(&out);
        handle(&store, &hist, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.rows[i]);
        }
        lines_free(&out);
    }
    return 0;
}
