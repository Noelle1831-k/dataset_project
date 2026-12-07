#include "app.h"

void do_init(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    long long cash = 0;
    long long capacity = 0;
    if (count != 3) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!int_arg(tokens, count, 1, &cash) || !int_arg(tokens, count, 2, &capacity)) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (cash < 0 || capacity < 0) {
        strcpy(out, ERR_RANGE);
        return;
    }
    state->ready = 1;
    state->cash = cash;
    state->capacity = capacity;
    state->tick = 0;
    state->holding = 0;
    state->cogs = 0;
    state->sku_count = 0;
    state->hist_count = 0;
    snprintf(out, OUT_SIZE, "OK INIT %lld %lld", cash, capacity);
}

void dispatch(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    if (strcmp(tokens[0], "INIT") == 0) {
        do_init(state, tokens, count, out);
    } else if (strcmp(tokens[0], "BUY") == 0) {
        cmd_buy(state, tokens, count, out);
    } else if (strcmp(tokens[0], "SELL") == 0) {
        cmd_sell(state, tokens, count, out);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(state, tokens, count, out);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(state, tokens, count, out);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(state, tokens, count, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(state, tokens, count, out);
    } else {
        strcpy(out, ERR_CMD);
    }
}

int run(FILE *input) {
    State *state = (State *)malloc(sizeof(State));
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    char out[OUT_SIZE];
    if (state == NULL) {
        return 1;
    }
    state_init(state);
    while (fgets(line, sizeof(line), input) != NULL) {
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(state, tokens, count, out);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    free(state);
    return 0;
}

int main(void) {
    return run(stdin);
}
