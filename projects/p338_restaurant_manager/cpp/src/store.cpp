#include "app.hpp"

State new_state(int cash, int stock) {
    State state{};
    state.cash = cash;
    state.stock = stock;
    state.tick = 0;
    state.revenue = 0;
    state.plates = 0;
    state.cost = 0;
    return state;
}

Dish *find_dish(State &state, const std::string &name) {
    for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
        if (state.dishes[i].name == name) {
            return &state.dishes[i];
        }
    }
    return nullptr;
}

Staff *find_staff(State &state, int id) {
    for (std::size_t i = 0; i < state.staff.size(); i += 1) {
        if (state.staff[i].id == id) {
            return &state.staff[i];
        }
    }
    return nullptr;
}

int total_capacity(const State &state) {
    int cap = BASE_CAPACITY;
    for (std::size_t i = 0; i < state.staff.size(); i += 1) {
        cap += state.staff[i].skill * 10;
    }
    return cap;
}

int total_wages(const State &state) {
    int total = 0;
    for (std::size_t i = 0; i < state.staff.size(); i += 1) {
        total += state.staff[i].wage;
    }
    return total;
}

State snapshot(const State &state) {
    return state;
}

void restore(State &state, const State &snap) {
    state = snap;
}
