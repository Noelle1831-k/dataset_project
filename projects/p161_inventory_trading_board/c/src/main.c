#include "app.h"

static Board board;
static char output[262144];

void dispatch(Board *game, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap) {
    if (strcmp(tokens[0], "INIT") == 0) {
        if (argc != 2) {
            output_set(out, cap, "ERR ARG");
            return;
        }
        ll gold = 0;
        if (!bounded_int(tokens[1], 0, 1000000000LL, &gold)) {
            output_set(out, cap, "ERR ARG");
            return;
        }
        board_reset(game, gold);
        snprintf(out, cap, "OK INIT %lld", gold);
        return;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        cmd_update(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "DEL") == 0) {
        cmd_delete(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "BUY") == 0) {
        cmd_buy(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "RATE") == 0) {
        cmd_rate(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "SEARCH") == 0) {
        cmd_search(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(game, tokens, argc, out, cap);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(game, tokens, argc, out, cap);
        return;
    }
    output_set(out, cap, "ERR COMMAND");
}

int main(void) {
    char line[4096];
    board_init(&board);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&board, tokens, count, output, sizeof(output));
        printf("%s\n", output);
    }
    board_clear(&board);
    return 0;
}
