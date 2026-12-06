#include "app.hpp"

std::string cmd_init(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &terrain = tokens[1];
    if (!valid_terrain(terrain)) {
        return "ERR TERRAIN";
    }
    int water = 0;
    int supplies = 0;
    if (!parse_int(tokens[2], water) || !parse_int(tokens[3], supplies)) {
        return "ERR SYNTAX";
    }
    if (!in_range(water, 0, 100000) || !in_range(supplies, 0, 100000)) {
        return "ERR RANGE";
    }
    reset_state(engine);
    engine.initialized = true;
    engine.terrain = terrain;
    engine.water = water;
    engine.supplies = supplies;
    return "OK INIT " + terrain + " day=0 water=" + std::to_string(water) + " supplies=" + std::to_string(supplies);
}

std::string cmd_add(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR SYNTAX";
    }
    if (!engine.initialized) {
        return "ERR STATE";
    }
    const std::string &animal_id = tokens[1];
    if (!valid_word(animal_id, 16, true)) {
        return "ERR ID";
    }
    if (find_animal(engine, animal_id) != nullptr) {
        return "ERR DUP_ID";
    }
    const std::string &species = tokens[2];
    if (!valid_word(species, 24, false)) {
        return "ERR SPECIES";
    }
    const std::string &habitat = tokens[3];
    if (!valid_terrain(habitat)) {
        return "ERR TERRAIN";
    }
    int rarity = 0;
    int points = 0;
    if (!parse_int(tokens[4], rarity) || !parse_int(tokens[5], points)) {
        return "ERR SYNTAX";
    }
    if (!in_range(rarity, 1, 5) || !in_range(points, 1, 1000)) {
        return "ERR RANGE";
    }
    if (animal_count(engine) >= MAX_ANIMALS) {
        return "ERR CAPACITY";
    }
    push_snapshot(engine);
    Animal animal;
    animal.id = animal_id;
    animal.species = species;
    animal.habitat = habitat;
    animal.rarity = rarity;
    animal.points = points;
    animal.tracked = 0;
    animal.distance = 0;
    animal.photos = 0;
    animal.best_quality = 0;
    animal.score = points;
    add_animal(engine, animal);
    return "OK ADD id=" + animal_id + " animals=" + std::to_string(animal_count(engine));
}

std::string cmd_track(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    if (!engine.initialized) {
        return "ERR STATE";
    }
    Animal *animal = find_animal(engine, tokens[1]);
    if (animal == nullptr) {
        return "ERR NOT_FOUND";
    }
    int distance = 0;
    if (!parse_int(tokens[2], distance)) {
        return "ERR SYNTAX";
    }
    if (!in_range(distance, 1, 500)) {
        return "ERR RANGE";
    }
    int factor = 1;
    if (engine.terrain == "delta") {
        factor = 2;
    } else if (engine.terrain == "highland") {
        factor = 3;
    }
    int water_cost = distance * factor;
    if (engine.water < water_cost || engine.supplies < 1) {
        return "ERR RESOURCE";
    }
    push_snapshot(engine);
    engine.water -= water_cost;
    engine.supplies -= 1;
    engine.day += 1;
    animal->tracked = 1;
    animal->distance += distance;
    int gain = distance / 2 + animal->rarity;
    animal->score += gain;
    return "OK TRACK id=" + animal->id + " gain=" + std::to_string(gain) + " water=" + std::to_string(engine.water) +
        " supplies=" + std::to_string(engine.supplies) + " score=" + std::to_string(animal->score);
}

std::string cmd_photo(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    if (!engine.initialized) {
        return "ERR STATE";
    }
    Animal *animal = find_animal(engine, tokens[1]);
    if (animal == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (!animal->tracked) {
        return "ERR UNTRACKED";
    }
    int quality = 0;
    if (!parse_int(tokens[2], quality)) {
        return "ERR SYNTAX";
    }
    if (!in_range(quality, 1, 10)) {
        return "ERR RANGE";
    }
    if (engine.supplies < quality || engine.water < 2) {
        return "ERR RESOURCE";
    }
    push_snapshot(engine);
    engine.supplies -= quality;
    engine.water -= 2;
    engine.day += 1;
    animal->photos += 1;
    if (quality > animal->best_quality) {
        animal->best_quality = quality;
    }
    int gain = (animal->points * quality) / (animal->rarity + 1) + quality * animal->rarity;
    animal->score += gain;
    return "OK PHOTO id=" + animal->id + " quality=" + std::to_string(quality) + " gain=" + std::to_string(gain) +
        " supplies=" + std::to_string(engine.supplies) + " photos=" + std::to_string(animal->photos) +
        " score=" + std::to_string(animal->score);
}

std::string cmd_remove(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    if (!engine.initialized) {
        return "ERR STATE";
    }
    if (find_animal(engine, tokens[1]) == nullptr) {
        return "ERR NOT_FOUND";
    }
    push_snapshot(engine);
    remove_animal(engine, tokens[1]);
    engine.day += 1;
    return "OK REMOVE id=" + tokens[1] + " animals=" + std::to_string(animal_count(engine));
}
