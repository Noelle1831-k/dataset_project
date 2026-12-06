#include "app.hpp"

bool mutate_build(State &state, int type_id, std::string &error) {
    error.clear();
    if (static_cast<int>(state.structures.size()) >= MAX_STRUCTURES) {
        error = "ERR LIMIT";
        return false;
    }
    int metal_cost = base_cost(type_id, 0);
    int energy_cost = base_cost(type_id, 1);
    int food_cost = base_cost(type_id, 2);
    int science_cost = base_cost(type_id, 3);
    if (state.metal < metal_cost || state.energy < energy_cost
            || state.food < food_cost || state.science < science_cost) {
        error = "ERR RESOURCE";
        return false;
    }
    state.metal -= metal_cost;
    state.energy -= energy_cost;
    state.food -= food_cost;
    state.science -= science_cost;
    Structure item{state.next_id, type_id, 1};
    state.next_id += 1;
    state.structures.push_back(item);
    return true;
}

bool mutate_upgrade(State &state, int structure_id, std::string &error) {
    error.clear();
    Structure *item = find_structure(state, structure_id);
    if (item == nullptr) {
        error = "ERR ID";
        return false;
    }
    if (item->level >= MAX_LEVEL) {
        error = "ERR MAX";
        return false;
    }
    int cost[4];
    for (int resource = 0; resource < 4; resource += 1) {
        cost[resource] = base_cost(item->type, resource) * item->level;
    }
    if (state.metal < cost[0] || state.energy < cost[1]
            || state.food < cost[2] || state.science < cost[3]) {
        error = "ERR RESOURCE";
        return false;
    }
    state.metal -= cost[0];
    state.energy -= cost[1];
    state.food -= cost[2];
    state.science -= cost[3];
    item->level += 1;
    return true;
}

bool mutate_demolish(State &state, int structure_id, std::string &error) {
    error.clear();
    Structure *item = find_structure(state, structure_id);
    if (item == nullptr) {
        error = "ERR ID";
        return false;
    }
    if (item->type == 0) {
        int remaining = total_capacity(state) - 4 * item->level;
        if (remaining < state.pop) {
            error = "ERR CAPACITY";
            return false;
        }
    }
    for (int resource = 0; resource < 4; resource += 1) {
        int salvage = base_cost(item->type, resource) * item->level / 2;
        if (resource == 0) {
            state.metal = clamp_resource(state.metal + salvage);
        } else if (resource == 1) {
            state.energy = clamp_resource(state.energy + salvage);
        } else if (resource == 2) {
            state.food = clamp_resource(state.food + salvage);
        } else {
            state.science = clamp_resource(state.science + salvage);
        }
    }
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        if (state.structures[index].id == structure_id) {
            state.structures.erase(state.structures.begin()
                                   + static_cast<int>(index));
            break;
        }
    }
    return true;
}

void advance_state(State &state, int ticks) {
    for (int offset = 0; offset < ticks; offset += 1) {
        int next_tick = state.tick + 1;
        Rates rates = compute_rates(state);
        int solar = rates.energy;
        int farm = rates.food;
        if (state.planet == "MARS" && next_tick % 5 == 0) {
            solar /= 2;
            state.alerts += 1;
        }
        if (state.planet == "EUROPA" && next_tick % 7 == 0) {
            farm /= 2;
            state.alerts += 1;
        }
        int available = state.energy + solar;
        bool powered = false;
        if (available >= rates.energy_cost) {
            state.energy = available - rates.energy_cost;
            powered = true;
        } else {
            state.energy = 0;
            state.alerts += 1;
        }
        int farm_output = powered ? farm : 0;
        int lab_food = powered ? rates.food_cost : 0;
        state.food = clamp_resource(state.food + farm_output);
        int need = state.pop + lab_food;
        if (state.food < need) {
            state.food = 0;
            if (state.pop > 0) {
                state.pop -= 1;
            }
            state.alerts += 1;
        } else {
            state.food -= need;
        }
        int capacity = total_capacity(state);
        if (powered && state.food >= 3 && state.pop < capacity
                && next_tick % 2 == 0) {
            state.food -= 2;
            state.pop += 1;
        }
        if (powered) {
            state.metal = clamp_resource(state.metal + rates.metal);
            state.science = clamp_resource(state.science + rates.science);
        }
        state.tick = next_tick;
    }
}
