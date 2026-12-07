#include "app.h"

#define MAX_UNDO_STEPS 1000

static void make_args(const TokenList *tokens, TokenList *args) {
    args->count = tokens->count - 1;
    for (int i = 1; i < tokens->count; i++) {
        snprintf(args->tokens[i - 1], MAX_TOKEN, "%s", tokens->tokens[i]);
    }
}

static void run_list(Store *store, TokenList *args) {
    if (args->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    char instrument[MAX_INSTRUMENT];
    char order[MAX_INSTRUMENT];
    lower_copy(args->tokens[0], instrument, sizeof(instrument));
    lower_copy(args->tokens[2], order, sizeof(order));
    if (strcmp(instrument, "*") != 0 && !valid_instrument(instrument)) {
        printf("ERR INSTRUMENT\n");
        return;
    }
    int min_bars = 0;
    if (!parse_int_token(args->tokens[1], 0, 1000, &min_bars)) {
        printf("ERR RANGE\n");
        return;
    }
    if (strcmp(order, "id") != 0 && strcmp(order, "beats") != 0 &&
        strcmp(order, "bars") != 0) {
        printf("ERR ORDER\n");
        return;
    }
    Track filtered[MAX_TRACKS];
    int count = filter_tracks(store, instrument, min_bars, filtered, MAX_TRACKS);
    sort_tracks(filtered, count, order);
    for (int i = 0; i < count; i++) {
        printf("TRACK %s %s %d %d %d %d\n",
               filtered[i].id, filtered[i].instrument, filtered[i].beats,
               filtered[i].bars, filtered[i].gain, filtered[i].active);
    }
    printf("END %d\n", count);
}

static void run_undo(Store *store, History *history, TokenList *args) {
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int steps = 0;
    if (!parse_int_token(args->tokens[0], 1, MAX_UNDO_STEPS, &steps)) {
        printf("ERR RANGE\n");
        return;
    }
    int applied = undo_steps(history, store, steps);
    printf("OK UNDO %d %d\n", steps, applied);
}

static void dispatch(Store *store, History *history, const char *command,
                     TokenList *args) {
    char out[256];
    if (strcmp(command, "TEMPO") == 0) {
        do_tempo(store, history, args, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        do_add(store, history, args, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "SET") == 0) {
        do_set(store, history, args, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        do_del(store, history, args, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        run_undo(store, history, args);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        run_list(store, args);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (args->count != 0) {
            printf("ERR ARGS\n");
            return;
        }
        build_stats(store, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store store;
    static History history;
    char line[4096];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        TokenList args;
        split_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char command[MAX_INSTRUMENT];
        upper_copy(tokens.tokens[0], command, sizeof(command));
        if (strcmp(command, "EOF") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        make_args(&tokens, &args);
        dispatch(&store, &history, command, &args);
    }
    return 0;
}
