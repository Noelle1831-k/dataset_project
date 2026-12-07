#include "app.hpp"

Hero make_hero(const std::string &id, const std::string &name,
               long long power, long long energy) {
    Hero hero;
    hero.id = id;
    hero.name = name;
    hero.power = power;
    hero.energy = energy;
    hero.wins = 0;
    hero.losses = 0;
    hero.score = 0;
    hero.streak = 0;
    hero.active = true;
    return hero;
}

Store make_store() {
    Store store;
    store.heroes.clear();
    store.epoch = 0;
    return store;
}

void reset_store(Store &store) {
    store.heroes.clear();
    store.epoch += 1;
}

std::vector<Hero> snapshot_store(const Store &store) {
    return store.heroes;
}

void restore_store(Store &store, const std::vector<Hero> &saved) {
    store.heroes = saved;
    store.epoch += 1;
}

Hero *get_hero(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].id == id) {
            return &store.heroes[i];
        }
    }
    return nullptr;
}

bool add_hero(Store &store, const Hero &hero) {
    if (store.heroes.size() >= 256) {
        return false;
    }
    if (get_hero(store, hero.id) != nullptr) {
        return false;
    }
    store.heroes.push_back(hero);
    return true;
}

std::vector<Hero *> active_heroes(Store &store) {
    std::vector<Hero *> result;
    for (std::size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].active) {
            result.push_back(&store.heroes[i]);
        }
    }
    return result;
}

int hero_count(const Store &store) {
    return static_cast<int>(store.heroes.size());
}
