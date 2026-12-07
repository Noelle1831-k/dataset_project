"""Mission state container, enemy index and snapshot copying."""

from parser import TYPES, WEAPONS

MAX_ENEMIES = 64
MAX_HISTORY = 64
MAX_TICKS = 50
MAX_HP = 1000
MAX_AMMO = 999
MAX_ARMOR = 500

WEAPON_STATS = {
    "PISTOL": {"power": 20, "cost": 1, "reward": 60},
    "RIFLE": {"power": 35, "cost": 2, "reward": 90},
    "SHOTGUN": {"power": 60, "cost": 3, "reward": 140},
}

TYPE_STATS = {
    "GRUNT": {"weak": 5, "reward": 100},
    "HEAVY": {"weak": 0, "reward": 250},
    "SNIPER": {"weak": 8, "reward": 300},
    "BOSS": {"weak": 0, "reward": 1000},
}


def new_state():
    return {
        "init": False,
        "hp": 0,
        "max_hp": 0,
        "ammo": 0,
        "ammo_cap": 0,
        "armor": 0,
        "weapon": "PISTOL",
        "cover": 0,
        "tick": 0,
        "score": 0,
        "kills": 0,
        "shots": 0,
        "status": "ACTIVE",
        "enemies": [],
        "history": [],
    }


def find_enemy(state, eid):
    for enemy in state["enemies"]:
        if enemy["id"] == eid:
            return enemy
    return None


def find_index(state, eid):
    pos = 0
    while pos < len(state["enemies"]):
        if state["enemies"][pos]["id"] == eid:
            return pos
        pos += 1
    return -1


def alive_count(state):
    total = 0
    for enemy in state["enemies"]:
        if enemy["alive"]:
            total += 1
    return total


def dead_count(state):
    return len(state["enemies"]) - alive_count(state)


def total_threat(state):
    total = 0
    for enemy in state["enemies"]:
        if enemy["alive"]:
            total += enemy["threat"]
    return total


def copy_state(state):
    enemies = []
    for enemy in state["enemies"]:
        enemies.append(dict(enemy))
    clone = dict(state)
    clone["enemies"] = enemies
    clone["history"] = []
    return clone


def restore_state(state, snapshot):
    for key in snapshot:
        if key == "enemies" or key == "history":
            continue
        state[key] = snapshot[key]
    state["enemies"] = []
    for enemy in snapshot["enemies"]:
        state["enemies"].append(dict(enemy))


def is_ready(state):
    return state["init"] is True


def can_spawn(state):
    return len(state["enemies"]) < MAX_ENEMIES
