#include "app.h"

static void trim_history(State *state) {
    while (state->hist_count > MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                sizeof(Snapshot) * (size_t)(state->hist_count - 1));
        state->hist_count -= 1;
    }
}

void cmd_buy(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    long long qty = 0;
    long long cost = 0;
    long long spend = 0;
    long long pooled = 0;
    Sku *sku = NULL;
    if (count != 4) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!int_arg(tokens, count, 2, &qty) || !int_arg(tokens, count, 3, &cost)) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (qty < 1 || cost < 0) {
        strcpy(out, ERR_RANGE);
        return;
    }
    if (!valid_sku(tokens[1])) {
        strcpy(out, ERR_SKU);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    spend = qty * cost;
    if (spend > state->cash) {
        strcpy(out, ERR_CASH);
        return;
    }
    if (total_onhand(state) + qty > state->capacity) {
        strcpy(out, ERR_CAPACITY);
        return;
    }
    sku = ensure_sku(state, tokens[1]);
    if (sku == NULL) {
        strcpy(out, ERR_CAPACITY);
        return;
    }
    push_history(state);
    pooled = sku->on_hand * sku->avg_cost + spend;
    sku->avg_cost = pooled / (sku->on_hand + qty);
    sku->on_hand += qty;
    state->cash -= spend;
    state->tick += 1;
    accrue_holding(state);
    trim_history(state);
    snprintf(out, OUT_SIZE, "OK BUY %s %lld %lld", sku->name, sku->on_hand, state->cash);
}

void cmd_sell(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    long long qty = 0;
    long long price = 0;
    long long fulfilled = 0;
    long long missed = 0;
    long long earned = 0;
    Sku *sku = NULL;
    if (count != 4) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!int_arg(tokens, count, 2, &qty) || !int_arg(tokens, count, 3, &price)) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (qty < 1 || price < 0) {
        strcpy(out, ERR_RANGE);
        return;
    }
    if (!valid_sku(tokens[1])) {
        strcpy(out, ERR_SKU);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    sku = ensure_sku(state, tokens[1]);
    if (sku == NULL) {
        strcpy(out, ERR_CAPACITY);
        return;
    }
    push_history(state);
    fulfilled = qty < sku->on_hand ? qty : sku->on_hand;
    missed = qty - fulfilled;
    earned = fulfilled * price;
    sku->on_hand -= fulfilled;
    sku->sold += fulfilled;
    sku->revenue += earned;
    sku->demand += qty;
    sku->stockouts += missed;
    state->cash += earned;
    state->cogs += fulfilled * sku->avg_cost;
    state->tick += 1;
    accrue_holding(state);
    trim_history(state);
    snprintf(out, OUT_SIZE, "OK SELL %s %lld %lld %lld", sku->name, fulfilled, missed,
             state->cash);
}
