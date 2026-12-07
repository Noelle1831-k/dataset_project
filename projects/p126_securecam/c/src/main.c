#include "app.h"

void dispatch(State *state, const TokenList *tokens, Result *out) {
    const char *name = tokens->items[0];
    if (strcmp(name, "CAM_ADD") == 0) {
        do_add(state, tokens, out);
    } else if (strcmp(name, "CAM_UPDATE") == 0) {
        do_update(state, tokens, out);
    } else if (strcmp(name, "CAM_DEL") == 0) {
        do_del(state, tokens, out);
    } else if (strcmp(name, "EVENT") == 0) {
        do_event(state, tokens, out);
    } else if (strcmp(name, "QUERY") == 0) {
        do_query(state, tokens, out);
    } else if (strcmp(name, "RANK") == 0) {
        do_rank(state, tokens, out);
    } else if (strcmp(name, "STATS") == 0) {
        do_stats(state, tokens, out);
    } else if (strcmp(name, "UNDO") == 0) {
        do_undo(state, tokens, out);
    } else {
        result_add(out, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    State *state = (State *)calloc(1, sizeof(State));
    if (state == NULL) {
        return 1;
    }
    char line[16384];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        Result out;
        out.count = 0;
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.count != 1) {
                result_add(&out, "ERR ARG_COUNT");
                printf("%s\n", out.lines[0]);
                continue;
            }
            break;
        }
        dispatch(state, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    free(state);
    return 0;
}
