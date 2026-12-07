MAX_ENTITIES = 64
MAX_HISTORY = 64
SHIELD_CAP = 50
LASER_CAP = 10


def make_state(hull, energy, shield_value, laser):
    """Construct the complete mutable world, including usable undo history."""
    return {
        "ship": {
            "hull": hull,
            "max_hull": hull,
            "energy": energy,
            "max_energy": energy,
            "shield": shield_value,
            "laser": laser,
            "x": 0,
            "y": 0,
        },
        "tick": 0,
        "score": 0,
        "kills": 0,
        "damage": 0,
        "entities": [],
        "history": [],
    }


def find_index(state, entity_id):
    """Linear id lookup preserving insertion order for snapshots."""
    entities = state["entities"]
    for index in range(len(entities)):
        if entities[index]["id"] == entity_id:
            return index
    return -1


def find_at(state, x_value, y_value):
    """Return the entity occupying a grid cell, or None."""
    for entity in state["entities"]:
        if entity["x"] == x_value and entity["y"] == y_value:
            return entity
    return None


def add_entity(state, kind, entity_id, x_value, y_value, hp, threat):
    if len(state["entities"]) >= MAX_ENTITIES:
        return False
    entity = {
        "id": entity_id,
        "kind": kind,
        "x": x_value,
        "y": y_value,
        "hp": hp,
        "max_hp": hp,
        "threat": threat,
    }
    state["entities"].append(entity)
    return True


def remove_index(state, index):
    """Remove one element while keeping the remaining order deterministic."""
    if 0 <= index < len(state["entities"]):
        del state["entities"][index]
        return True
    return False


def count_kind(state, kind):
    total = 0
    for entity in state["entities"]:
        if entity["kind"] == kind:
            total += 1
    return total


def ship_down(state):
    return state["ship"]["hull"] <= 0
