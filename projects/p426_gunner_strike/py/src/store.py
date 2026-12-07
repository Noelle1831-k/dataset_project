"""Game state container, enemy roster indexing and run initialization."""

MAX_ENEMIES = 12
MAX_HISTORY = 20
X_LIMIT = 500


def new_state():
    state = {
        "init": False,
        "hp": 0,
        "maxhp": 0,
        "ammo": 0,
        "score": 0,
        "tick": 0,
        "x": 0,
        "kills": 0,
        "combo": 0,
        "best": 0,
        "power": 0,
        "armor": 0,
        "ammo_up": 0,
        "enemies": [],
        "history": [],
    }
    return state


def reset_state(state, hp, ammo):
    state["init"] = True
    state["hp"] = hp
    state["maxhp"] = hp
    state["ammo"] = ammo
    state["score"] = 0
    state["tick"] = 0
    state["x"] = 0
    state["kills"] = 0
    state["combo"] = 0
    state["best"] = 0
    state["power"] = 0
    state["armor"] = 0
    state["ammo_up"] = 0
    state["enemies"] = []
    state["history"] = []


def find_enemy(state, eid):
    enemies = state["enemies"]
    for index in range(len(enemies)):
        if enemies[index]["id"] == eid:
            return index
    return -1


def add_enemy(state, eid, hp, armor, reward):
    record = {
        "id": eid,
        "hp": hp,
        "maxhp": hp,
        "armor": armor,
        "reward": reward,
        "alive": True,
    }
    state["enemies"].append(record)
    return len(state["enemies"]) - 1


def roster_size(state):
    return len(state["enemies"])


def alive_count(state):
    count = 0
    for record in state["enemies"]:
        if record["alive"]:
            count += 1
    return count
