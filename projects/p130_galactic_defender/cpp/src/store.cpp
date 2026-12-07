#include "app.hpp"

using namespace std;

GameState create_state(int planets) {
    GameState state;
    state.planet_count = planets;
    state.initialized = true;
    state.ships = vector<Ship>();
    return state;
}

int state_capacity(const GameState &state) {
    return state.planet_count * 8;
}

int planet_value(int planet, int planet_count) {
    if (planet_count <= 0) {
        return 0;
    }
    return ((planet * planet + 3 * planet + 7) % 11) + 1;
}

Ship *find_ship(GameState &state, int ship_id) {
    for (int i = 0; i < (int)state.ships.size(); i += 1) {
        if (state.ships[i].id == ship_id) {
            return &state.ships[i];
        }
    }
    return NULL;
}

const Ship *find_ship(const GameState &state, int ship_id) {
    for (int i = 0; i < (int)state.ships.size(); i += 1) {
        if (state.ships[i].id == ship_id) {
            return &state.ships[i];
        }
    }
    return NULL;
}

int alive_count(const GameState &state) {
    int total = 0;
    for (const Ship &ship : state.ships) {
        if (ship.alive == 1) {
            total += 1;
        }
    }
    return total;
}

void add_ship(GameState &state, const Ship &ship) {
    state.ships.push_back(ship);
}

vector<int> ship_ids_at(const GameState &state, int planet) {
    vector<int> ids;
    for (const Ship &ship : state.ships) {
        if (ship.alive == 1 && ship.planet == planet) {
            ids.push_back(ship.id);
        }
    }
    for (int i = 0; i < (int)ids.size(); i += 1) {
        for (int j = i + 1; j < (int)ids.size(); j += 1) {
            if (ids[j] < ids[i]) {
                int temp = ids[i];
                ids[i] = ids[j];
                ids[j] = temp;
            }
        }
    }
    return ids;
}
