"""Empire state container, unit tables and lookup helpers."""

HOME = "HOME"
UNIT_CAP = 48

UNIT_COST = {"INF": 10, "ARC": 15, "CAV": 25}
UNIT_ATK = {"INF": 3, "ARC": 4, "CAV": 6}
UNIT_SUP = {"INF": 1, "ARC": 1, "CAV": 2}

ENEMY_TERRITORIES = (
    ("NORTH", 24),
    ("SOUTH", 36),
    ("EAST", 52),
    ("WEST", 68),
    ("CAPITAL", 96),
)


def empty_state():
    """Return the pre-INIT state in which every command fails with NOT_INIT."""
    return {"inited": False, "gold": 0, "cap": 0, "units": [], "terrs": []}


def new_state(gold, supply_cap):
    """Build a fresh empire with the home territory and fixed enemy forts."""
    terrs = [{"name": HOME, "defense": 0, "base": 0, "owned": True}]
    for name, defense in ENEMY_TERRITORIES:
        terrs.append({"name": name, "defense": defense, "base": defense, "owned": False})
    return {"inited": True, "gold": gold, "cap": supply_cap, "units": [], "terrs": terrs}


def find_unit(state, unit_id):
    """Return the index of a live unit, or -1 when the id is unknown."""
    index = 0
    while index < len(state["units"]):
        if state["units"][index]["id"] == unit_id:
            return index
        index += 1
    return -1


def find_terr(state, name):
    """Return the territory record matching a name, or None."""
    for terr in state["terrs"]:
        if terr["name"] == name:
            return terr
    return None


def supply_used(state):
    """Total supply consumed by all live units."""
    total = 0
    for unit in state["units"]:
        total += unit["count"] * UNIT_SUP[unit["type"]]
    return total


def owned_count(state):
    """Number of territories currently flying the empire flag."""
    count = 0
    for terr in state["terrs"]:
        if terr["owned"]:
            count += 1
    return count


def clone(state):
    """Deep copy the mutable state so an undo snapshot cannot alias live data."""
    units = []
    for unit in state["units"]:
        units.append({"id": unit["id"], "type": unit["type"],
                      "count": unit["count"], "terr": unit["terr"]})
    terrs = []
    for terr in state["terrs"]:
        terrs.append({"name": terr["name"], "defense": terr["defense"],
                      "base": terr["base"], "owned": terr["owned"]})
    return {"inited": state["inited"], "gold": state["gold"],
            "cap": state["cap"], "units": units, "terrs": terrs}


def remove_unit(state, index):
    """Delete a unit by index, preserving the order of the remaining units."""
    if index < 0 or index >= len(state["units"]):
        return False
    del state["units"][index]
    return True
