#include "app.hpp"

namespace {

int distance_to(const Entity &entity, const Ship &ship) {
    int dx = entity.x - ship.x;
    int dy = entity.y - ship.y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx > dy ? dx : dy;
}

void retaliate(GameState &state) {
    Ship &ship = state.ship;
    int incoming = 0;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        Entity &entity = state.entities[index];
        if (entity.kind != 'E' || entity.hp <= 0 || entity.threat <= 0) {
            continue;
        }
        if (distance_to(entity, ship) > 5) {
            continue;
        }
        int hit = entity.threat;
        incoming += hit;
        int absorbed = ship.shield < hit ? ship.shield : hit;
        ship.shield -= absorbed;
        ship.hull -= hit - absorbed;
        if (ship.hull < 0) {
            ship.hull = 0;
        }
    }
    state.damage += incoming;
}

void advance(GameState &state) {
    state.tick += 1;
    retaliate(state);
}

}

namespace mutations {

GameState init_game(int hull, int energy, int shield_value, int laser) {
    return store::make_state(hull, energy, shield_value, laser);
}

std::string spawn(GameState &state, char kind, const std::string &entity_id,
                  int x_value, int y_value, int hp, int threat) {
    if (store::ship_down(state)) {
        return "SHIP_DOWN";
    }
    if (store::find_index(state, entity_id) >= 0) {
        return "DUP";
    }
    if (kind == 'E') {
        if (hp < 1 || hp > 100 || threat < 0 || threat > 20) {
            return "DOMAIN";
        }
    } else if (kind == 'O') {
        if (hp < 1 || hp > 20 || threat != 0) {
            return "DOMAIN";
        }
    } else if (hp < 1 || hp > 10 || threat < 1 || threat > 3) {
        return "DOMAIN";
    }
    if (static_cast<int>(state.entities.size()) >= MAX_ENTITIES) {
        return "CAP";
    }
    history::push(state);
    store::add_entity(state, kind, entity_id, x_value, y_value, hp, threat);
    return "";
}

FireResult fire(GameState &state, const std::string &entity_id, int power) {
    FireResult result;
    result.ok = false;
    result.err = "";
    result.damage = 0;
    result.hp = 0;
    result.killed = false;
    if (store::ship_down(state)) {
        result.err = "SHIP_DOWN";
        return result;
    }
    int index = store::find_index(state, entity_id);
    if (index < 0) {
        result.err = "NO_TARGET";
        return result;
    }
    Entity &target = state.entities[index];
    if (target.kind != 'E') {
        result.err = "NO_TARGET";
        return result;
    }
    int cost = power * 2;
    if (state.ship.energy < cost) {
        result.err = "ENERGY";
        return result;
    }
    history::push(state);
    state.ship.energy -= cost;
    int damage = state.ship.laser * power + 2;
    target.hp -= damage;
    bool killed = target.hp <= 0;
    int remaining = target.hp;
    if (killed) {
        state.score += target.max_hp * 5 + target.threat * 10 + state.tick;
        state.kills += 1;
        store::remove_index(state, index);
    }
    advance(state);
    result.ok = true;
    result.damage = damage;
    result.hp = killed ? 0 : remaining;
    result.killed = killed;
    return result;
}

MoveResult move(GameState &state, int dx, int dy) {
    MoveResult result;
    result.ok = false;
    result.err = "";
    result.collected = false;
    result.x = 0;
    result.y = 0;
    if (store::ship_down(state)) {
        result.err = "SHIP_DOWN";
        return result;
    }
    int nx = state.ship.x + dx;
    int ny = state.ship.y + dy;
    if (nx < -100 || nx > 100 || ny < -100 || ny > 100) {
        result.err = "BOUNDS";
        return result;
    }
    Entity *occupant = store::find_at(state, nx, ny);
    if (occupant != nullptr && occupant->kind != 'P') {
        result.err = "BLOCKED";
        return result;
    }
    history::push(state);
    if (occupant != nullptr) {
        result.collected = true;
        result.collected_id = occupant->id;
        int amount = occupant->hp;
        int mode = occupant->threat;
        if (mode == 1) {
            state.ship.laser += amount;
            if (state.ship.laser > LASER_CAP) {
                state.ship.laser = LASER_CAP;
            }
        } else if (mode == 2) {
            state.ship.shield += amount;
            if (state.ship.shield > SHIELD_CAP) {
                state.ship.shield = SHIELD_CAP;
            }
        } else {
            state.ship.energy += amount;
            if (state.ship.energy > state.ship.max_energy) {
                state.ship.energy = state.ship.max_energy;
            }
        }
        state.score += amount * 5;
        store::remove_index(state, store::find_index(state, result.collected_id));
    }
    state.ship.x = nx;
    state.ship.y = ny;
    advance(state);
    result.ok = true;
    result.x = nx;
    result.y = ny;
    return result;
}

std::string raise_shield(GameState &state, int amount) {
    if (store::ship_down(state)) {
        return "SHIP_DOWN";
    }
    if (state.ship.shield + amount > SHIELD_CAP) {
        return "CAP";
    }
    if (state.ship.energy < amount * 2) {
        return "ENERGY";
    }
    history::push(state);
    state.ship.energy -= amount * 2;
    state.ship.shield += amount;
    advance(state);
    return "";
}

}
