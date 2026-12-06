#include "app.h"

const char *mutate_build(State *state, int type_id) {
    int metal_cost = base_cost(type_id, 0);
    int energy_cost = base_cost(type_id, 1);
    int food_cost = base_cost(type_id, 2);
    int science_cost = base_cost(type_id, 3);
    Structure item;
    if (state->structure_count >= MAX_STRUCTURES) {
        return "ERR LIMIT";
    }
    if (state->metal < metal_cost || state->energy < energy_cost
            || state->food < food_cost || state->science < science_cost) {
        return "ERR RESOURCE";
    }
    state->metal -= metal_cost;
    state->energy -= energy_cost;
    state->food -= food_cost;
    state->science -= science_cost;
    item.id = state->next_id;
    item.type = type_id;
    item.level = 1;
    state->structures[state->structure_count] = item;
    state->structure_count += 1;
    state->next_id += 1;
    return NULL;
}

const char *mutate_upgrade(State *state, int structure_id) {
    Structure *item = find_structure(state, structure_id);
    int cost[4] = {0, 0, 0, 0};
    int resource = 0;
    if (item == NULL) {
        return "ERR ID";
    }
    if (item->level >= MAX_LEVEL) {
        return "ERR MAX";
    }
    for (resource = 0; resource < 4; resource += 1) {
        cost[resource] = base_cost(item->type, resource) * item->level;
    }
    if (state->metal < cost[0] || state->energy < cost[1]
            || state->food < cost[2] || state->science < cost[3]) {
        return "ERR RESOURCE";
    }
    state->metal -= cost[0];
    state->energy -= cost[1];
    state->food -= cost[2];
    state->science -= cost[3];
    item->level += 1;
    return NULL;
}

const char *mutate_demolish(State *state, int structure_id) {
    Structure *item = find_structure(state, structure_id);
    int salvage[4] = {0, 0, 0, 0};
    int resource = 0;
    int index = 0;
    if (item == NULL) {
        return "ERR ID";
    }
    if (item->type == 0) {
        int remaining = total_capacity(state) - 4 * item->level;
        if (remaining < state->pop) {
            return "ERR CAPACITY";
        }
    }
    for (resource = 0; resource < 4; resource += 1) {
        salvage[resource] = base_cost(item->type, resource) * item->level / 2;
    }
    state->metal = clamp_resource(state->metal + salvage[0]);
    state->energy = clamp_resource(state->energy + salvage[1]);
    state->food = clamp_resource(state->food + salvage[2]);
    state->science = clamp_resource(state->science + salvage[3]);
    for (index = 0; index < state->structure_count; index += 1) {
        if (state->structures[index].id == structure_id) {
            int move = 0;
            for (move = index; move + 1 < state->structure_count; move += 1) {
                state->structures[move] = state->structures[move + 1];
            }
            state->structure_count -= 1;
            break;
        }
    }
    return NULL;
}

void advance_state(State *state, int ticks) {
    int offset = 0;
    for (offset = 0; offset < ticks; offset += 1) {
        int next_tick = state->tick + 1;
        Rates rates = compute_rates(state);
        int solar = rates.energy;
        int farm = rates.food;
        int available = 0;
        int powered = 0;
        int farm_output = 0;
        int lab_food = 0;
        int need = 0;
        int capacity = 0;
        if (strcmp(state->planet, "MARS") == 0 && next_tick % 5 == 0) {
            solar /= 2;
            state->alerts += 1;
        }
        if (strcmp(state->planet, "EUROPA") == 0 && next_tick % 7 == 0) {
            farm /= 2;
            state->alerts += 1;
        }
        available = state->energy + solar;
        if (available >= rates.energy_cost) {
            state->energy = available - rates.energy_cost;
            powered = 1;
        } else {
            state->energy = 0;
            state->alerts += 1;
        }
        farm_output = powered ? farm : 0;
        lab_food = powered ? rates.food_cost : 0;
        state->food = clamp_resource(state->food + farm_output);
        need = state->pop + lab_food;
        if (state->food < need) {
            state->food = 0;
            if (state->pop > 0) {
                state->pop -= 1;
            }
            state->alerts += 1;
        } else {
            state->food -= need;
        }
        capacity = total_capacity(state);
        if (powered && state->food >= 3 && state->pop < capacity
                && next_tick % 2 == 0) {
            state->food -= 2;
            state->pop += 1;
        }
        if (powered) {
            state->metal = clamp_resource(state->metal + rates.metal);
            state->science = clamp_resource(state->science + rates.science);
        }
        state->tick = next_tick;
    }
}
