#include "app.h"

ll trunc_div(ll num, ll den) {
    if (den <= 0) {
        return 0;
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}

ll tick_revenue(const State *state) {
    ll demand_bp = 20000 - state->price_bp;
    ll scaled = state->base_rev * demand_bp / 10000;
    ll factor = 10000 + 500 * state->levels[1] + 400 * state->levels[3];
    return scaled * factor / 10000;
}

ll tick_opex(const State *state) {
    ll raw = 10000 - 600 * state->levels[2] - 300 * state->levels[0];
    ll cost_factor = raw > 2000 ? raw : 2000;
    return state->base_opex * cost_factor / 10000;
}

void do_init(const Tokens *tokens, State *state, Lines *out) {
    lines_reset(out);
    if (tokens->count != 4) {
        lines_push(out, "ERR SYNTAX");
        return;
    }
    ll values[3];
    int index = 0;
    while (index < 3) {
        if (!parse_nonneg(tokens->tokens[index + 1], &values[index])) {
            lines_push(out, "ERR ARG");
            return;
        }
        if (values[index] > MAX_MONEY) {
            lines_push(out, "ERR RANGE");
            return;
        }
        index += 1;
    }
    State fresh;
    new_state(&fresh);
    fresh.initialized = 1;
    fresh.cash = values[0];
    fresh.base_rev = values[1];
    fresh.base_opex = values[2];
    copy_state(state, &fresh);
    snprintf(out->lines[0], LINE_LEN, "OK INIT %lld", values[0]);
    out->count = 1;
}

void do_step(const Tokens *tokens, State *state, Lines *out) {
    lines_reset(out);
    if (tokens->count != 2) {
        lines_push(out, "ERR SYNTAX");
        return;
    }
    ll count = 0;
    if (!parse_nonneg(tokens->tokens[1], &count)) {
        lines_push(out, "ERR ARG");
        return;
    }
    if (count < 1 || count > 60) {
        lines_push(out, "ERR RANGE");
        return;
    }
    if (!state->initialized) {
        lines_push(out, "ERR NO_INIT");
        return;
    }
    if (state->ticks + count > TICK_BUDGET) {
        lines_push(out, "ERR CAP");
        return;
    }
    ll revenue = tick_revenue(state);
    ll opex = tick_opex(state);
    ll net = revenue - opex;
    ll delta = net * count;
    if (state->cash + delta < 0) {
        lines_push(out, "ERR INSOLVENT");
        return;
    }
    if (state->ticks == 0) {
        state->best = net;
        state->worst = net;
    } else {
        if (net > state->best) {
            state->best = net;
        }
        if (net < state->worst) {
            state->worst = net;
        }
    }
    ll tick = 0;
    while (tick < count) {
        state->nets[state->net_count] = net;
        state->net_count += 1;
        tick += 1;
    }
    state->ticks += count;
    state->total_rev += revenue * count;
    state->total_opex += opex * count;
    state->cash += delta;
    snprintf(out->lines[0], LINE_LEN, "OK STEP %lld %lld %lld %lld", count, revenue * count, opex * count, delta);
    out->count = 1;
}

void do_invest(const Tokens *tokens, State *state, Lines *out) {
    lines_reset(out);
    if (tokens->count != 3) {
        lines_push(out, "ERR SYNTAX");
        return;
    }
    char dept[MAX_TOKEN_LEN];
    upper_copy(dept, tokens->tokens[1], MAX_TOKEN_LEN);
    int code = dept_code(dept);
    if (code < 0) {
        lines_push(out, "ERR ARG");
        return;
    }
    ll amount = 0;
    if (!parse_nonneg(tokens->tokens[2], &amount)) {
        lines_push(out, "ERR ARG");
        return;
    }
    if (amount > MAX_MONEY) {
        lines_push(out, "ERR RANGE");
        return;
    }
    if (amount < 10000) {
        lines_push(out, "ERR RANGE");
        return;
    }
    if (!state->initialized) {
        lines_push(out, "ERR NO_INIT");
        return;
    }
    if (amount > state->cash) {
        lines_push(out, "ERR NO_FUNDS");
        return;
    }
    state->cash -= amount;
    state->dept_invest[code] += amount;
    state->invested += amount;
    ll level = level_for(state->dept_invest[code]);
    state->levels[code] = level;
    snprintf(out->lines[0], LINE_LEN, "OK INVEST %s %lld %lld %lld", dept, level, state->dept_invest[code], state->cash);
    out->count = 1;
}

void do_price(const Tokens *tokens, State *state, Lines *out) {
    lines_reset(out);
    if (tokens->count != 2) {
        lines_push(out, "ERR SYNTAX");
        return;
    }
    ll price = 0;
    if (!parse_nonneg(tokens->tokens[1], &price)) {
        lines_push(out, "ERR ARG");
        return;
    }
    if (price < 5000 || price > 15000) {
        lines_push(out, "ERR RANGE");
        return;
    }
    if (!state->initialized) {
        lines_push(out, "ERR NO_INIT");
        return;
    }
    state->price_bp = price;
    snprintf(out->lines[0], LINE_LEN, "OK PRICE %lld", price);
    out->count = 1;
}
