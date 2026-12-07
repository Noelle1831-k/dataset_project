#include "app.hpp"

namespace app {

Sku::Sku(const std::string &label)
    : name(label),
      on_hand(0),
      avg_cost(0),
      sold(0),
      revenue(0),
      stockouts(0),
      demand(0) {}

State::State()
    : ready(false), cash(0), capacity(0), tick(0), holding(0), cogs(0), skus(), history() {}

Sku *find_sku(State &state, const std::string &name) {
    for (std::size_t i = 0; i < state.skus.size(); ++i) {
        if (state.skus[i].name == name) {
            return &state.skus[i];
        }
    }
    return nullptr;
}

Sku *ensure_sku(State &state, const std::string &name) {
    Sku *existing = find_sku(state, name);
    if (existing != nullptr) {
        return existing;
    }
    state.skus.push_back(Sku(name));
    return &state.skus.back();
}

long long total_onhand(const State &state) {
    long long units = 0;
    for (const Sku &sku : state.skus) {
        units += sku.on_hand;
    }
    return units;
}

std::size_t sku_count(const State &state) {
    return state.skus.size();
}

void accrue_holding(State &state) {
    state.holding += total_onhand(state);
}

}  // namespace app
