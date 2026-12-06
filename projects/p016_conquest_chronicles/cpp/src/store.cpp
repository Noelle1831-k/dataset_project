#include "app.hpp"

using namespace std;

Store::Store(int gold_value, int food_value) {
    gold = gold_value;
    food = food_value;
}

Territory *Store::find(int id) {
    for (size_t index = 0; index < items.size(); index += 1) {
        if (items[index].id == id) {
            return &items[index];
        }
    }
    return nullptr;
}

void Store::add(const Territory &item) {
    items.push_back(item);
}

bool Store::remove(int id) {
    for (size_t index = 0; index < items.size(); index += 1) {
        if (items[index].id == id) {
            items.erase(items.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

int Store::count() const {
    return static_cast<int>(items.size());
}

Snapshot Store::snapshot() const {
    Snapshot state;
    state.gold = gold;
    state.food = food;
    state.items = items;
    return state;
}

void Store::restore(const Snapshot &state) {
    gold = state.gold;
    food = state.food;
    items = state.items;
}
