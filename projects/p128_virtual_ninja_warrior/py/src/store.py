"""Entity containers and deterministic level generation."""

MAX_HISTORY = 64
WEAPONS = {"KATANA": 14, "SHURIKEN": 8, "STAFF": 11}


def new_state():
    state = {
        "level": 0,
        "energy": 0,
        "max_energy": 0,
        "stealth": 0,
        "position": 0,
        "score": 0,
        "tick": 0,
        "defeated": 0,
        "down": 0,
        "enemies": [],
        "history": [],
    }
    return state


def rooms_for(level):
    return 5 * level


def generate_enemies(level):
    enemies = []
    count = 4 + level
    for index in range(count):
        hp = 24 + ((index * 17 + level * 11) % 37)
        armor = (index * 5 + level * 3) % 7
        threat = hp * 2 + armor * 3 + (index % 3) * level
        record = {
            "id": index + 1,
            "hp": hp,
            "max_hp": hp,
            "armor": armor,
            "threat": threat,
            "alive": 1,
        }
        enemies.append(record)
    return enemies


def find_enemy(state, enemy_id):
    for enemy in state["enemies"]:
        if enemy["id"] == enemy_id:
            return enemy
    return None


def alive_enemies(state):
    living = []
    for enemy in state["enemies"]:
        if enemy["alive"] == 1:
            living.append(enemy)
    return living


def copy_enemies(enemies):
    frozen = []
    for enemy in enemies:
        frozen.append(dict(enemy))
    return frozen


def snapshot(state):
    saved = dict(state)
    saved["enemies"] = copy_enemies(state["enemies"])
    saved["history"] = []
    return saved
