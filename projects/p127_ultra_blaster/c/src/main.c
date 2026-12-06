#include "app.h"

static void op_init(State *state, History *hist, const Tokens *args, int *ready, char *out) {
    if (args->count != 3) {
        fail_text(out, "ARGS");
        return;
    }
    int width = 0;
    int height = 0;
    int fuel = 0;
    int ok = parse_sector(args->items[0], &width);
    ok = ok && parse_sector(args->items[1], &height);
    ok = ok && bounded_uint(args->items[2], 0, FUEL_CAP, &fuel);
    if (!ok) {
        fail_text(out, "DOMAIN");
        return;
    }
    init_state(state, width, height, fuel);
    history_clear(hist);
    *ready = 1;
    sprintf(out, "OK INIT %d %d", width, height);
}

static int dispatch(State *state, History *hist, int *ready, const Tokens *tokens, char *out) {
    char cmd[TOKEN_LEN];
    strcpy(cmd, tokens->items[0]);
    upper_text(cmd);
    Tokens args;
    tokens_init(&args);
    int i = 1;
    while (i < tokens->count) {
        strcpy(args.items[args.count], tokens->items[i]);
        args.count += 1;
        i += 1;
    }
    if (strcmp(cmd, "INIT") == 0) {
        op_init(state, hist, &args, ready, out);
        return 0;
    }
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (!*ready) {
        fail_text(out, "NO_INIT");
        return 0;
    }
    if (strcmp(cmd, "SPAWN") == 0) {
        op_spawn(state, hist, &args, out);
    } else if (strcmp(cmd, "MOVE") == 0) {
        op_move(state, hist, &args, out);
    } else if (strcmp(cmd, "FIRE") == 0) {
        op_fire(state, hist, &args, out);
    } else if (strcmp(cmd, "UPGRADE") == 0) {
        op_upgrade(state, hist, &args, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        history_undo(hist, state, out);
    } else if (strcmp(cmd, "QUERY") == 0) {
        op_query(state, &args, out);
    } else if (strcmp(cmd, "RANK") == 0) {
        op_rank(state, &args, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        op_stats(state, out);
    } else if (strcmp(cmd, "STATE") == 0) {
        op_state(state, out);
    } else {
        fail_text(out, "UNKNOWN");
    }
    return 0;
}

int main(void) {
    State state;
    History hist;
    int ready = 0;
    char line[8192];
    char out[131072];
    init_state(&state, 0, 0, 0);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokens_init(&tokens);
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        out[0] = '\0';
        if (dispatch(&state, &hist, &ready, &tokens, out)) {
            break;
        }
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    free(hist.items);
    return 0;
}
