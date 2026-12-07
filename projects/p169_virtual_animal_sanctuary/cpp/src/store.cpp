#include "app.hpp"

#include <cstddef>

State new_state() {
    State state;
    state.initialized = false;
    state.capacity = 0;
    state.food = 0;
    state.released = 0;
    state.steps = 0;
    return state;
}

State init_state(int capacity, int food) {
    State state = new_state();
    state.initialized = true;
    state.capacity = capacity;
    state.food = food;
    return state;
}

int find_index(const State &state, const std::string &animal_id) {
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        if (state.animals[i].id == animal_id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Animal *find_animal(State &state, const std::string &animal_id) {
    int index = find_index(state, animal_id);
    if (index < 0) {
        return nullptr;
    }
    return &state.animals[static_cast<std::size_t>(index)];
}

bool add_animal(State &state, const Animal &animal) {
    if (count_animals(state) >= state.capacity) {
        return false;
    }
    state.animals.push_back(animal);
    return true;
}

bool remove_animal(State &state, int index, Animal &removed) {
    if (index < 0 || index >= count_animals(state)) {
        return false;
    }
    std::size_t pos = static_cast<std::size_t>(index);
    removed = state.animals[pos];
    state.animals.erase(state.animals.begin() + static_cast<std::vector<Animal>::difference_type>(pos));
    return true;
}

Snapshot snapshot(const State &state) {
    Snapshot record;
    record.animals = state.animals;
    record.food = state.food;
    record.released = state.released;
    record.steps = state.steps;
    return record;
}

void restore(State &state, const Snapshot &record) {
    state.animals = record.animals;
    state.food = record.food;
    state.released = record.released;
    state.steps = record.steps;
}

int count_animals(const State &state) {
    return static_cast<int>(state.animals.size());
}
