#include "app.h"

int collect_entries(const State *state, Entry *entries, int max_entries) {
    int count = 0;
    int i;
    for (i = 0; i < state->dish_count && count < max_entries; i += 1) {
        const Dish *dish = &state->dishes[i];
        if (dish->plates <= 0) {
            continue;
        }
        strcpy(entries[count].name, dish->name);
        entries[count].net = dish->revenue - dish->cost;
        entries[count].plates = dish->plates;
        count += 1;
    }
    return count;
}

int collect_prices(const State *state, int *prices, int max_prices) {
    int count = 0;
    int i;
    for (i = 0; i < state->dish_count && count < max_prices; i += 1) {
        prices[count] = state->dishes[i].price;
        count += 1;
    }
    return count;
}

BestDish best_by_net(const State *state) {
    BestDish best;
    best.found = false;
    best.net = 0;
    best.name[0] = '\0';
    int i;
    for (i = 0; i < state->dish_count; i += 1) {
        const Dish *dish = &state->dishes[i];
        if (dish->plates <= 0) {
            continue;
        }
        int net = dish->revenue - dish->cost;
        if (!best.found || net > best.net) {
            best.found = true;
            best.net = net;
            strcpy(best.name, dish->name);
        } else if (net == best.net && strcmp(dish->name, best.name) < 0) {
            strcpy(best.name, dish->name);
        }
    }
    return best;
}

int count_active_staff(const State *state) {
    int active = 0;
    int i;
    for (i = 0; i < state->staff_count; i += 1) {
        if (state->staff[i].skill > 0) {
            active += 1;
        }
    }
    return active;
}
