#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void cmd_init(GameState *state, History *hist, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    long long cash = -1;
    long long capacity = -1;
    parse_int(tokens[1], &cash);
    parse_int(tokens[2], &capacity);
    if (!in_range(cash, 0, MAX_CASH)) {
        fail("ARG");
        return;
    }
    if (!in_range(capacity, 1, MAX_CAPACITY)) {
        fail("ARG");
        return;
    }
    state_reset(state, cash, capacity);
    history_clear(hist);
    printf("OK INIT day=0 cash=%lld capacity=%lld\n", cash, capacity);
}

static void cmd_stock(GameState *state, History *hist, char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        fail("SYNTAX");
        return;
    }
    long long qty = -1;
    long long cost = -1;
    parse_int(tokens[2], &qty);
    parse_int(tokens[3], &cost);
    Snapshot snap;
    snapshot_state(state, &snap);
    const char *code = apply_stock(state, tokens[1], qty, cost);
    if (code != NULL) {
        fail(code);
        return;
    }
    history_push(hist, &snap);
    Sku *sku = find_sku(state, tokens[1]);
    printf("OK STOCK %s qty=%lld cost=%lld cash=%lld\n", sku->id, sku->qty, sku->cost, state->cash);
}

static void cmd_price(GameState *state, History *hist, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    long long price = -1;
    parse_int(tokens[2], &price);
    Snapshot snap;
    snapshot_state(state, &snap);
    const char *code = apply_price(state, tokens[1], price);
    if (code != NULL) {
        fail(code);
        return;
    }
    history_push(hist, &snap);
    printf("OK PRICE %s price=%lld\n", tokens[1], price);
}

static void cmd_staff(GameState *state, History *hist, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    long long wage = -1;
    parse_int(tokens[2], &wage);
    Snapshot snap;
    snapshot_state(state, &snap);
    const char *code = apply_staff(state, tokens[1], wage);
    if (code != NULL) {
        fail(code);
        return;
    }
    history_push(hist, &snap);
    if (wage == 0) {
        printf("OK FIRE %s staff=%d\n", tokens[1], state->staff_len);
    } else {
        printf("OK STAFF %s wage=%lld\n", tokens[1], wage);
    }
}

static void cmd_step(GameState *state, History *hist, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        fail("SYNTAX");
        return;
    }
    long long days = -1;
    parse_int(tokens[1], &days);
    if (!in_range(days, 1, MAX_DAYS)) {
        fail("ARG");
        return;
    }
    if (!state->ready) {
        fail("STATE");
        return;
    }
    if (state->cash < 0) {
        fail("BANKRUPT");
        return;
    }
    Snapshot snap;
    snapshot_state(state, &snap);
    const char *code = advance_game(state, days);
    if (code != NULL) {
        fail(code);
        return;
    }
    history_push(hist, &snap);
    long long net = state->revenue - state->cogs - state->wages;
    printf("OK STEP days=%lld day=%lld cash=%lld revenue=%lld profit=%lld\n",
           days, state->day, state->cash, state->revenue, net);
}

static void cmd_undo(GameState *state, History *hist) {
    if (!history_undo(hist, state)) {
        fail("NO_UNDO");
        return;
    }
    printf("OK UNDO day=%lld cash=%lld\n", state->day, state->cash);
}

static void cmd_report(const GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count < 2) {
        fail("SYNTAX");
        return;
    }
    char mode[MAX_TOKEN];
    upper_copy(tokens[1], mode, MAX_TOKEN);
    if (strcmp(mode, "STATE") == 0) {
        if (count != 2) {
            fail("SYNTAX");
            return;
        }
        print_state(state);
    } else if (strcmp(mode, "LIST") == 0) {
        if (count != 2) {
            fail("SYNTAX");
            return;
        }
        print_sku_list(state);
    } else if (strcmp(mode, "QUERY") == 0) {
        if (count != 3) {
            fail("SYNTAX");
            return;
        }
        if (!print_query(state, tokens[2])) {
            fail("NO_SKU");
        }
    } else if (strcmp(mode, "RANK") == 0) {
        if (count != 3) {
            fail("SYNTAX");
            return;
        }
        long long k = -1;
        parse_int(tokens[2], &k);
        if (!in_range(k, 1, MAX_RANK)) {
            fail("ARG");
            return;
        }
        print_rank(state, k);
    } else if (strcmp(mode, "STATS") == 0) {
        if (count != 2) {
            fail("SYNTAX");
            return;
        }
        print_stats(state);
    } else {
        fail("SYNTAX");
    }
}

int main(void) {
    GameState state;
    History hist;
    state_init(&state);
    history_init(&hist);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_ARGS][MAX_TOKEN];
        int count = split_line(line, tokens, MAX_ARGS);
        if (count == 0) {
            continue;
        }
        char verb[MAX_TOKEN];
        upper_copy(tokens[0], verb, MAX_TOKEN);
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        if (strcmp(verb, "INIT") == 0) {
            cmd_init(&state, &hist, tokens, count);
            continue;
        }
        if (!state.ready) {
            fail("STATE");
            continue;
        }
        if (strcmp(verb, "STOCK") == 0) {
            cmd_stock(&state, &hist, tokens, count);
        } else if (strcmp(verb, "PRICE") == 0) {
            cmd_price(&state, &hist, tokens, count);
        } else if (strcmp(verb, "STAFF") == 0) {
            cmd_staff(&state, &hist, tokens, count);
        } else if (strcmp(verb, "STEP") == 0) {
            cmd_step(&state, &hist, tokens, count);
        } else if (strcmp(verb, "UNDO") == 0) {
            if (count != 1) {
                fail("SYNTAX");
            } else {
                cmd_undo(&state, &hist);
            }
        } else if (strcmp(verb, "REPORT") == 0) {
            cmd_report(&state, tokens, count);
        } else {
            fail("SYNTAX");
        }
    }
    history_clear(&hist);
    return 0;
}
