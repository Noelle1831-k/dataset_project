#include "app.hpp"

namespace app {

static void trim_history(State &state) {
    while (state.history.size() > 64) {
        state.history.erase(state.history.begin());
    }
}

std::string cmd_buy(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return ERR_ARGS;
    }
    long long qty = 0;
    long long cost = 0;
    if (!int_arg(tokens, 2, qty) || !int_arg(tokens, 3, cost)) {
        return ERR_ARGS;
    }
    if (qty < 1 || cost < 0) {
        return ERR_RANGE;
    }
    if (!valid_sku(tokens[1])) {
        return ERR_SKU;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    long long spend = qty * cost;
    if (spend > state.cash) {
        return ERR_CASH;
    }
    if (total_onhand(state) + qty > state.capacity) {
        return ERR_CAPACITY;
    }
    Sku *sku = ensure_sku(state, tokens[1]);
    push(state);
    long long pooled = sku->on_hand * sku->avg_cost + spend;
    sku->avg_cost = pooled / (sku->on_hand + qty);
    sku->on_hand += qty;
    state.cash -= spend;
    state.tick += 1;
    accrue_holding(state);
    trim_history(state);
    return "OK BUY " + sku->name + " " + std::to_string(sku->on_hand) + " " +
           std::to_string(state.cash);
}

std::string cmd_sell(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return ERR_ARGS;
    }
    long long qty = 0;
    long long price = 0;
    if (!int_arg(tokens, 2, qty) || !int_arg(tokens, 3, price)) {
        return ERR_ARGS;
    }
    if (qty < 1 || price < 0) {
        return ERR_RANGE;
    }
    if (!valid_sku(tokens[1])) {
        return ERR_SKU;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    Sku *sku = ensure_sku(state, tokens[1]);
    push(state);
    long long fulfilled = qty < sku->on_hand ? qty : sku->on_hand;
    long long missed = qty - fulfilled;
    long long earned = fulfilled * price;
    sku->on_hand -= fulfilled;
    sku->sold += fulfilled;
    sku->revenue += earned;
    sku->demand += qty;
    sku->stockouts += missed;
    state.cash += earned;
    state.cogs += fulfilled * sku->avg_cost;
    state.tick += 1;
    accrue_holding(state);
    trim_history(state);
    return "OK SELL " + sku->name + " " + std::to_string(fulfilled) + " " +
           std::to_string(missed) + " " + std::to_string(state.cash);
}

}  // namespace app
