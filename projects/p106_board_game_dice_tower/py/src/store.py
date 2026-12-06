"""Entity containers, configuration state and the deterministic number stream."""

MODULUS = 2147483647
MULTIPLIER = 48271
MAX_ROLLS = 400
MAX_HISTORY = 48


def next_rng(store):
    value = (store["rng"] * MULTIPLIER) % MODULUS
    store["rng"] = value
    return value


def make_store(sides, dice, levels, seed):
    stream = seed % MODULUS
    if stream <= 0:
        stream += MODULUS - 1
    return {
        "sides": sides,
        "dice": dice,
        "levels": levels,
        "seed": seed,
        "rng": stream,
        "rolls": [],
        "next_id": 1,
        "history": [],
        "inited": False,
    }


def add_roll(store, faces):
    roll = {"id": store["next_id"], "faces": list(faces), "total": sum(faces)}
    store["rolls"].append(roll)
    store["next_id"] += 1
    return roll


def find_roll(store, roll_id):
    index = 0
    while index < len(store["rolls"]):
        roll = store["rolls"][index]
        if roll["id"] == roll_id:
            return roll
        index += 1
    return None


def count_rolls(store):
    return len(store["rolls"])


def is_full(store):
    return len(store["rolls"]) >= MAX_ROLLS


def config_of(store):
    return (store["sides"], store["dice"], store["levels"])


def apply_config(store, sides, dice, levels):
    store["sides"] = sides
    store["dice"] = dice
    store["levels"] = levels
