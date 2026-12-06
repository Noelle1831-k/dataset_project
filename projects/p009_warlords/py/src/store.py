"""Province storage, terrain tables and world snapshot primitives."""

MAX_PROVINCES = 256

CAPACITY = {"plains": 5000, "hills": 4000, "forest": 4500, "capital": 8000}
DEFENSE = {"plains": 20, "forest": 80, "hills": 120, "capital": 200}
ATTACK = {"plains": 30, "forest": 10, "hills": 5, "capital": 40}
SCORE_BONUS = {"plains": 0, "forest": 25, "hills": 50, "capital": 100}


def new_world():
    """Create an empty mutable world container."""
    return {"provinces": []}


def clear_world(world):
    """Remove all entities while preserving the world dictionary identity."""
    world["provinces"] = []


def copy_world(world):
    """Take a deep enough snapshot for deterministic undo replay."""
    provinces = []
    for province in world["provinces"]:
        copy = {}
        for key in ("id", "name", "owner", "terrain", "troops", "gold"):
            copy[key] = province[key]
        provinces.append(copy)
    return {"provinces": provinces}


def find_index(world, province_id):
    """Locate a province index by id, or -1 when it is absent."""
    provinces = world["provinces"]
    for index in range(len(provinces)):
        if provinces[index]["id"] == province_id:
            return index
    return -1


def get_province(world, province_id):
    """Return the province dictionary with the requested id, or None."""
    index = find_index(world, province_id)
    if index < 0:
        return None
    return world["provinces"][index]


def province_count(world):
    """Count live provinces in constant time for the list container."""
    return len(world["provinces"])


def add_record(world, province_id, name, owner, terrain, troops, gold):
    """Append a freshly validated province and return its dictionary."""
    province = {
        "id": province_id,
        "name": name,
        "owner": owner,
        "terrain": terrain,
        "troops": troops,
        "gold": gold,
    }
    world["provinces"].append(province)
    return province


def terrain_capacity(terrain):
    """Return maximum garrison size for a terrain kind."""
    return CAPACITY[terrain]


def terrain_defense(terrain):
    """Return the fixed defense bonus used by raid combat."""
    return DEFENSE[terrain]


def terrain_attack(terrain):
    """Return the fixed attack bonus used by raid combat."""
    return ATTACK[terrain]


def score_bonus(terrain):
    """Return the deterministic ranking bonus for a terrain kind."""
    return SCORE_BONUS[terrain]
