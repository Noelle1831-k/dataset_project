#include "app.hpp"

std::vector<Entry> ranked_entries(const State &state) {
    std::vector<Entry> entries;
    for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
        const Dish &dish = state.dishes[i];
        if (dish.plates <= 0) {
            continue;
        }
        Entry entry{dish.name, dish.revenue - dish.cost, dish.plates};
        entries.push_back(entry);
    }
    return entries;
}

std::vector<int> price_list(const State &state) {
    std::vector<int> prices;
    for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
        prices.push_back(state.dishes[i].price);
    }
    std::sort(prices.begin(), prices.end());
    return prices;
}

BestDish best_by_net(const State &state) {
    BestDish best{false, "-", 0};
    for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
        const Dish &dish = state.dishes[i];
        if (dish.plates <= 0) {
            continue;
        }
        int net = dish.revenue - dish.cost;
        if (!best.found || net > best.net) {
            best.found = true;
            best.name = dish.name;
            best.net = net;
        } else if (net == best.net && dish.name < best.name) {
            best.name = dish.name;
        }
    }
    return best;
}

int count_active_staff(const State &state) {
    int active = 0;
    for (std::size_t i = 0; i < state.staff.size(); i += 1) {
        if (state.staff[i].skill > 0) {
            active += 1;
        }
    }
    return active;
}

int menu_size(const State &state) {
    return static_cast<int>(state.dishes.size());
}
