"""Entity containers, lookup indexes and state (de)serialisation."""

HULL_START = 100
HULL_CAP = 200
FUEL_CAP = 300
LEVEL_CAP = 5


def new_enemy(eid, x, y, hp, value):
    return {"id": eid, "x": x, "y": y, "hp": hp, "value": value, "alive": True}


def init_state(width, height, fuel):
    return {
        "tick": 0,
        "width": width,
        "height": height,
        "px": 0,
        "py": 0,
        "hull": HULL_START,
        "fuel": fuel,
        "level": 1,
        "score": 0,
        "credits": 0,
        "kills": 0,
        "collisions": 0,
        "over": False,
        "enemies": [],
    }


def find_enemy(state, eid):
    for enemy in state["enemies"]:
        if enemy["id"] == eid:
            return enemy
    return None


def alive_enemies(state):
    result = []
    for enemy in state["enemies"]:
        if enemy["alive"]:
            result.append(enemy)
    return result


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def snapshot(state):
    enemies = []
    for enemy in state["enemies"]:
        copy = {}
        for key in enemy:
            copy[key] = enemy[key]
        enemies.append(copy)
    copy_state = {}
    for key in state:
        copy_state[key] = state[key]
    copy_state["enemies"] = enemies
    return copy_state


def restore(state, snap):
    for key in state:
        if key != "enemies":
            state[key] = snap[key]
    state["enemies"] = []
    for enemy in snap["enemies"]:
        copy = {}
        for key in enemy:
            copy[key] = enemy[key]
        state["enemies"].append(copy)


def count_alive(state):
    total = 0
    for enemy in state["enemies"]:
        if enemy["alive"]:
            total += 1
    return total
