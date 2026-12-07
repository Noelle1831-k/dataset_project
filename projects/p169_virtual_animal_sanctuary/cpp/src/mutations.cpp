#include "app.hpp"

#include <cstddef>

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

std::string rescue(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5 && tokens.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        return "ERR ARGS";
    }
    std::string species;
    if (!parse_species(tokens[2], species)) {
        return "ERR SPECIES";
    }
    int age = 0;
    int health = 0;
    if (!parse_range(tokens[3], 0, 40, age) ||
        !parse_range(tokens[4], 0, 100, health)) {
        return "ERR RANGE";
    }
    std::string zone = "A";
    if (tokens.size() == 6 && !parse_zone(tokens[5], zone)) {
        return "ERR ZONE";
    }
    if (find_index(state, animal_id) >= 0) {
        return "ERR EXISTS";
    }
    if (count_animals(state) >= state.capacity) {
        return "ERR FULL";
    }
    Animal animal;
    animal.id = animal_id;
    animal.species = species;
    animal.age = age;
    animal.health = health;
    animal.food = 0;
    animal.zone = zone;
    record(state, "RESCUE " + animal_id);
    add_animal(state, animal);
    state.steps += 1;
    return "OK RESCUE " + animal_id;
}

std::string care(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARGS";
    }
    const std::string &animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        return "ERR ARGS";
    }
    int delta = 0;
    int units = 0;
    if (!parse_range(tokens[2], -50, 50, delta) ||
        !parse_range(tokens[3], 0, 100, units)) {
        return "ERR RANGE";
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == nullptr) {
        return "ERR NO_ANIMAL";
    }
    if (units > state.food) {
        return "ERR NO_FOOD";
    }
    record(state, "CARE " + animal_id);
    animal->health = clamp_value(animal->health + delta, 0, 100);
    animal->food = clamp_value(animal->food + units, 0, 100);
    state.food -= units;
    state.steps += 1;
    return "OK CARE " + animal_id + " " + std::to_string(animal->health) +
           " " + std::to_string(state.food);
}

std::string move(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        return "ERR ARGS";
    }
    std::string zone;
    if (!parse_zone(tokens[2], zone)) {
        return "ERR ZONE";
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == nullptr) {
        return "ERR NO_ANIMAL";
    }
    record(state, "MOVE " + animal_id);
    animal->zone = zone;
    state.steps += 1;
    return "OK MOVE " + animal_id + " " + zone;
}

std::string release(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        return "ERR ARGS";
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == nullptr) {
        return "ERR NO_ANIMAL";
    }
    std::string species = animal->species;
    record(state, "RELEASE " + animal_id);
    Animal removed;
    remove_animal(state, find_index(state, animal_id), removed);
    state.released += 1;
    state.steps += 1;
    return "OK RELEASE " + animal_id + " " + species;
}
