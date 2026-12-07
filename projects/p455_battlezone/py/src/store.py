"""Arena containers, class statistics and copy-on-undo state snapshots."""

import copy

DEFAULTS = {
    "LT": (60, 16, 2, 6, 4),
    "MT": (80, 20, 4, 5, 3),
    "HT": (100, 26, 7, 3, 2),
}


def new_state(width=0, height=0, initialized=False):
    """Build a complete empty state with all cumulative counters."""
    return {
        "w": width,
        "h": height,
        "initialized": initialized,
        "tanks": {},
        "powers": {},
        "destroyed": 0,
        "team_kills": {"A": 0, "B": 0},
        "team_damage": {"A": 0, "B": 0},
    }


def initialize(state, width, height):
    """Reset an existing state object in place so references stay valid."""
    fresh = new_state(width, height, True)
    state.clear()
    state.update(fresh)


def clone_state(state):
    """Deep-copy the arena so later mutations cannot alter a snapshot."""
    return copy.deepcopy(state)


def require_ready(state):
    if not state["initialized"]:
        from parser import EngineError

        raise EngineError("INIT")


def make_tank(entity_id, team, x, y, kind):
    hp, attack, armor, reach, ammo = DEFAULTS[kind]
    return {
        "id": entity_id,
        "team": team,
        "x": x,
        "y": y,
        "type": kind,
        "hp": hp,
        "maxhp": hp,
        "attack": attack,
        "armor": armor,
        "range": reach,
        "ammo": ammo,
        "shield": 0,
        "kills": 0,
        "damage": 0,
    }


def add_tank(state, tank):
    state["tanks"][tank["id"]] = tank


def find_tank(state, entity_id):
    return state["tanks"].get(entity_id)


def remove_tank(state, entity_id):
    return state["tanks"].pop(entity_id, None)


def add_power(state, power):
    state["powers"][power["id"]] = power


def find_power(state, power_id):
    return state["powers"].get(power_id)


def remove_power(state, power_id):
    return state["powers"].pop(power_id, None)


def tank_at(state, x, y, ignore_id=None):
    """Return a tank occupying a cell, optionally ignoring the mover."""
    for tank in state["tanks"].values():
        if tank["id"] != ignore_id and tank["x"] == x and tank["y"] == y:
            return tank
    return None


def power_at(state, x, y):
    for power in state["powers"].values():
        if power["x"] == x and power["y"] == y:
            return power
    return None


def team_alive(state, team):
    return sum(1 for tank in state["tanks"].values() if tank["team"] == team)


def team_hp_total(state):
    return sum(tank["hp"] for tank in state["tanks"].values())
