#include "app.hpp"

namespace store {

GameState make_state(int hull, int energy, int shield_value, int laser) {
    GameState state;
    state.ship.hull = hull;
    state.ship.max_hull = hull;
    state.ship.energy = energy;
    state.ship.max_energy = energy;
    state.ship.shield = shield_value;
    state.ship.laser = laser;
    state.ship.x = 0;
    state.ship.y = 0;
    state.tick = 0;
    state.score = 0;
    state.kills = 0;
    state.damage = 0;
    return state;
}

int find_index(const GameState &state, const std::string &entity_id) {
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        if (state.entities[index].id == entity_id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Entity *find_at(GameState &state, int x_value, int y_value) {
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        Entity &entity = state.entities[index];
        if (entity.x == x_value && entity.y == y_value) {
            return &entity;
        }
    }
    return nullptr;
}

bool add_entity(GameState &state, char kind, const std::string &id,
                int x_value, int y_value, int hp, int threat) {
    if (static_cast<int>(state.entities.size()) >= MAX_ENTITIES) {
        return false;
    }
    Entity entity;
    entity.id = id;
    entity.kind = kind;
    entity.x = x_value;
    entity.y = y_value;
    entity.hp = hp;
    entity.max_hp = hp;
    entity.threat = threat;
    state.entities.push_back(entity);
    return true;
}

bool remove_index(GameState &state, int index) {
    if (index < 0 || index >= static_cast<int>(state.entities.size())) {
        return false;
    }
    state.entities.erase(state.entities.begin() + index);
    return true;
}

int count_kind(const GameState &state, char kind) {
    int total = 0;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        if (state.entities[index].kind == kind) {
            total += 1;
        }
    }
    return total;
}

bool ship_down(const GameState &state) {
    return state.ship.hull <= 0;
}

}
