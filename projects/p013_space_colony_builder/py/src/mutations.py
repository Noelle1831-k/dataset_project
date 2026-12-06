"""State-changing colony operations and invariant checks."""

import analytics
import store


def build(state, type_id):
    if len(state.structures) >= store.MAX_STRUCTURES:
        return "ERR LIMIT"
    cost = store.base_cost(type_id)
    if state.metal < cost[0] or state.energy < cost[1]:
        return "ERR RESOURCE"
    if state.food < cost[2] or state.science < cost[3]:
        return "ERR RESOURCE"
    state.metal -= cost[0]
    state.energy -= cost[1]
    state.food -= cost[2]
    state.science -= cost[3]
    item = {"id": state.next_id, "type": type_id, "level": 1}
    state.next_id += 1
    state.structures.append(item)
    return None


def upgrade(state, structure_id):
    item = store.find_structure(state, structure_id)
    if item is None:
        return "ERR ID"
    if item["level"] >= store.MAX_LEVEL:
        return "ERR MAX"
    base = store.base_cost(item["type"])
    cost = (base[0] * item["level"], base[1] * item["level"],
            base[2] * item["level"], base[3] * item["level"])
    if (state.metal < cost[0] or state.energy < cost[1]
            or state.food < cost[2] or state.science < cost[3]):
        return "ERR RESOURCE"
    state.metal -= cost[0]
    state.energy -= cost[1]
    state.food -= cost[2]
    state.science -= cost[3]
    item["level"] += 1
    return None


def demolish(state, structure_id):
    item = store.find_structure(state, structure_id)
    if item is None:
        return "ERR ID"
    if item["type"] == 0:
        remaining = store.total_capacity(state) - 4 * item["level"]
        if remaining < state.pop:
            return "ERR CAPACITY"
    base = store.base_cost(item["type"])
    state.metal = store.clamp(state.metal + base[0] * item["level"] // 2)
    state.energy = store.clamp(state.energy + base[1] * item["level"] // 2)
    state.food = store.clamp(state.food + base[2] * item["level"] // 2)
    state.science = store.clamp(state.science + base[3] * item["level"] // 2)
    state.structures = [entry for entry in state.structures
                        if entry["id"] != structure_id]
    return None


def advance(state, ticks):
    config = store.planet_config(state.planet)
    for _ in range(ticks):
        next_tick = state.tick + 1
        rates = analytics.compute_rates(state)
        solar = rates["energy"]
        farm = rates["food"]
        if state.planet == "MARS" and next_tick % 5 == 0:
            solar //= 2
            state.alerts += 1
        if state.planet == "EUROPA" and next_tick % 7 == 0:
            farm //= 2
            state.alerts += 1
        available = state.energy + solar
        if available >= rates["energy_cost"]:
            state.energy = available - rates["energy_cost"]
            powered = True
        else:
            state.energy = 0
            powered = False
            state.alerts += 1
        farm_output = farm if powered else 0
        lab_food = rates["food_cost"] if powered else 0
        state.food = store.clamp(state.food + farm_output)
        need = state.pop + lab_food
        if state.food < need:
            state.food = 0
            if state.pop > 0:
                state.pop -= 1
            state.alerts += 1
        else:
            state.food -= need
        capacity = store.total_capacity(state)
        if (powered and state.food >= 3 and state.pop < capacity
                and next_tick % 2 == 0):
            state.food -= 2
            state.pop += 1
        if powered:
            state.metal = store.clamp(state.metal + rates["metal"])
            state.science = store.clamp(state.science + rates["science"])
        state.tick = next_tick
        if state.pop == 0 and len(state.structures) == 1:
            state.alerts += 0
    return None
