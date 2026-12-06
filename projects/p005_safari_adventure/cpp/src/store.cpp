#include "app.hpp"

Engine new_engine() {
    Engine engine;
    reset_state(engine);
    return engine;
}

void reset_state(Engine &engine) {
    engine.initialized = false;
    engine.terrain = "savanna";
    engine.day = 0;
    engine.water = 0;
    engine.supplies = 0;
    engine.animals.clear();
    engine.history.clear();
}

int animal_count(const Engine &engine) {
    return static_cast<int>(engine.animals.size());
}

Animal *find_animal(Engine &engine, const std::string &id) {
    for (Animal &animal : engine.animals) {
        if (animal.id == id) {
            return &animal;
        }
    }
    return nullptr;
}

const Animal *find_animal(const Engine &engine, const std::string &id) {
    for (const Animal &animal : engine.animals) {
        if (animal.id == id) {
            return &animal;
        }
    }
    return nullptr;
}

void add_animal(Engine &engine, const Animal &animal) {
    engine.animals.push_back(animal);
}

bool remove_animal(Engine &engine, const std::string &id) {
    for (std::size_t index = 0; index < engine.animals.size(); index += 1) {
        if (engine.animals[index].id == id) {
            engine.animals.erase(engine.animals.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

std::vector<Animal> sorted_animals(const Engine &engine) {
    std::vector<Animal> rows = engine.animals;
    std::sort(rows.begin(), rows.end(), [](const Animal &left, const Animal &right) {
        return left.id < right.id;
    });
    return rows;
}

int tracked_count(const Engine &engine) {
    int total = 0;
    for (const Animal &animal : engine.animals) {
        if (animal.tracked) {
            total += 1;
        }
    }
    return total;
}

int total_score(const Engine &engine) {
    int total = 0;
    for (const Animal &animal : engine.animals) {
        total += animal.score;
    }
    return total;
}

Snapshot clone_snapshot(const Engine &engine) {
    Snapshot snap;
    snap.terrain = engine.terrain;
    snap.day = engine.day;
    snap.water = engine.water;
    snap.supplies = engine.supplies;
    snap.animals = engine.animals;
    return snap;
}

void restore_snapshot(Engine &engine, const Snapshot &snap) {
    engine.terrain = snap.terrain;
    engine.day = snap.day;
    engine.water = snap.water;
    engine.supplies = snap.supplies;
    engine.animals = snap.animals;
    engine.initialized = true;
}
