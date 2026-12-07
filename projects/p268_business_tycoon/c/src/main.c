#include "app.h"

static void copy_upper(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

static int init_company(State *state, History *history, const Tokens *toks, Buffer *out) {
    ll cash = 0;
    ll capacity = 0;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!arg_range(toks, 1, 0, 1000000000000LL, &cash)) {
        return 0;
    }
    if (!arg_range(toks, 2, 0, 100000LL, &capacity)) {
        return 0;
    }
    state_reset(state, cash, capacity);
    history_clear(history);
    buf_add(out, "OK INIT %lld %lld", cash, capacity);
    return 1;
}

static int apply_hire(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!hire(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_fire(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!fire(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_raise(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!payraise(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_buy(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!buy(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_price(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!price(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_sell(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!sell(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_market(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!market(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int apply_step(State *state, History *history, const Tokens *toks, Buffer *out) {
    State dropped;
    history_push(history, state);
    if (!step(state, toks, out)) {
        history_pop(history, &dropped);
        return 0;
    }
    return 1;
}

static int known_command(const char *name) {
    static const char *keys[] = {
        "HIRE", "FIRE", "RAISE", "BUY", "PRICE", "SELL", "MARKET", "STEP",
        "TOP", "QUERY", "STATE", "STATS"
    };
    int count = (int)(sizeof(keys) / sizeof(keys[0]));
    int i = 0;
    while (i < count) {
        if (strcmp(name, keys[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int dispatch(State *state, History *history, const Tokens *toks, Buffer *out, int *quit) {
    char name[16];
    if (toks->count == 0) {
        return 1;
    }
    copy_upper(toks->items[0], name, sizeof(name));
    if (strcmp(name, "INIT") == 0) {
        return init_company(state, history, toks, out);
    }
    if (strcmp(name, "QUIT") == 0) {
        if (!need(toks, 1)) {
            return 0;
        }
        *quit = 1;
        return 1;
    }
    if (strcmp(name, "UNDO") == 0) {
        if (!state->initialized) {
            return fail("STATE");
        }
        return undo(state, history, toks, out);
    }
    if (!known_command(name)) {
        return fail("UNKNOWN");
    }
    if (!state->initialized) {
        return fail("STATE");
    }
    if (strcmp(name, "HIRE") == 0) {
        return apply_hire(state, history, toks, out);
    }
    if (strcmp(name, "FIRE") == 0) {
        return apply_fire(state, history, toks, out);
    }
    if (strcmp(name, "RAISE") == 0) {
        return apply_raise(state, history, toks, out);
    }
    if (strcmp(name, "BUY") == 0) {
        return apply_buy(state, history, toks, out);
    }
    if (strcmp(name, "PRICE") == 0) {
        return apply_price(state, history, toks, out);
    }
    if (strcmp(name, "SELL") == 0) {
        return apply_sell(state, history, toks, out);
    }
    if (strcmp(name, "MARKET") == 0) {
        return apply_market(state, history, toks, out);
    }
    if (strcmp(name, "STEP") == 0) {
        return apply_step(state, history, toks, out);
    }
    if (strcmp(name, "TOP") == 0) {
        return rank_top(state, toks, out);
    }
    if (strcmp(name, "QUERY") == 0) {
        return query(state, toks, out);
    }
    if (strcmp(name, "STATE") == 0) {
        return state_line(state, toks, out);
    }
    if (strcmp(name, "STATS") == 0) {
        return stats_line(state, toks, out);
    }
    return fail("UNKNOWN");
}

int main(void) {
    static char line[4096];
    State state;
    History history;
    Buffer out;
    Tokens toks;
    int quit = 0;
    memset(&state, 0, sizeof(state));
    memset(&history, 0, sizeof(history));
    while (!quit && fgets(line, sizeof(line), stdin) != NULL) {
        parse_tokens(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        buf_init(&out);
        if (!dispatch(&state, &history, &toks, &out, &quit)) {
            buf_init(&out);
            buf_add(&out, "ERR %s", g_error);
        }
        if (quit) {
            break;
        }
        if (out.len > 0) {
            fputs(out.text, stdout);
        }
    }
    return 0;
}
