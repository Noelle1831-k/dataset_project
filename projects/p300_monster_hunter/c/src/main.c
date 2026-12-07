#include "app.h"

void handle_init(World *w, char **tokens, int ntok) {
    long long args[1];
    if (!parse_args(tokens, ntok, 1, args)) {
        print_err("ARGS");
        return;
    }
    if (!in_range(args[0], 1, MAX_CAPACITY)) {
        print_err("RANGE");
        return;
    }
    reset_world(w, (int)args[0]);
    printf("OK INIT %lld\n", args[0]);
}

void handle_undo(World *w, char **tokens, int ntok) {
    long long args[1];
    if (!parse_args(tokens, ntok, 1, args)) {
        print_err("ARGS");
        return;
    }
    if (!in_range(args[0], 0, MAX_UNDO)) {
        print_err("RANGE");
        return;
    }
    printf("OK UNDO %d\n", rollback(w, (int)args[0]));
}

void dispatch(World *w, char **tokens, int ntok) {
    char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        handle_init(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "QUIT") == 0) {
        return;
    }
    if (!w->inited) {
        print_err("NOINIT");
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        handle_add(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "TRACK") == 0) {
        handle_track(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "STRIKE") == 0) {
        handle_strike(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "ESCAPE") == 0) {
        handle_escape(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        handle_undo(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        handle_query(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(w, tokens, ntok);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        handle_stats(w, tokens, ntok);
        return;
    }
    print_err("UNKNOWN");
}

int run_lines(FILE *input) {
    World *w = (World *)malloc(sizeof(World));
    if (w == NULL) {
        return 1;
    }
    init_world(w);

    char line[4096];
    while (fgets(line, (int)sizeof(line), input) != NULL) {
        char *tokens[MAX_TOKENS + 1];
        int ntok = split_line(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(w, tokens, ntok);
    }

    free(w);
    return 0;
}

int main(void) {
    return run_lines(stdin);
}
