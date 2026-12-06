#include "app.h"

void dispatch(Store *store, Journal *journal, char (*tokens)[TOKEN_MAX], int ntok) {
    const char *verb = tokens[0];
    char (*args)[TOKEN_MAX] = &tokens[1];
    int nargs = ntok - 1;
    if (strcmp(verb, "ADD") == 0) {
        do_add(store, journal, args, nargs);
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        do_upd(store, journal, args, nargs);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        do_del(store, journal, args, nargs);
        return;
    }
    if (strcmp(verb, "QUIZ") == 0) {
        do_quiz(store, journal, args, nargs);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        do_list(store, args, nargs);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        do_rank(store, args, nargs);
        return;
    }
    if (strcmp(verb, "PLAN") == 0) {
        do_plan(store, args, nargs);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        do_stats(store, args, nargs);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (nargs != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        undo_command(store, journal);
        return;
    }
    printf("ERR CMD\n");
}

int run_stream(void) {
    Store store;
    Journal journal;
    char line[LINE_MAX_CHARS];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    store_init(&store);
    journal.count = 0;
    while (fgets(line, LINE_MAX_CHARS, stdin) != NULL) {
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &journal, tokens, ntok);
    }
    return 0;
}

int main(void) {
    return run_stream();
}
