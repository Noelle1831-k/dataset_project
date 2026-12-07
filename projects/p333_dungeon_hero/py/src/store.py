"""Entity containers, snapshot cloning and link indexing for the dungeon."""

from parser import MAX_LINKS, MAX_ROOMS, valid_id


def new_state():
    """Build the empty world used before INIT runs."""
    return {"hero": None, "rooms": {}, "history": []}


def new_hero(maxhp, atk, defense, potions):
    """Create a hero positioned at the dungeon entrance."""
    return {
        "maxhp": maxhp,
        "hp": maxhp,
        "atk": atk,
        "def": defense,
        "gold": 0,
        "keys": 0,
        "potions": potions,
        "alive": 1,
        "room": "entrance",
    }


def new_room(rid, depth, ehp, eatk, gold, key, hidden):
    """Create one room record with a normalised empty link list."""
    return {
        "id": rid,
        "depth": depth,
        "ehp": ehp,
        "emax": ehp,
        "eatk": eatk,
        "gold": gold,
        "key": key,
        "hidden": hidden,
        "cleared": 1 if ehp == 0 else 0,
        "links": [],
    }


def clone_room(room):
    """Deep-copy a single room record including its link list."""
    copy = dict(room)
    copy["links"] = list(room["links"])
    return copy


def snapshot(state):
    """Capture hero and room state; history is deliberately excluded."""
    if state["hero"] is None:
        return {"hero": None, "rooms": {}, "history": []}
    return {
        "hero": dict(state["hero"]),
        "rooms": {rid: clone_room(room) for rid, room in state["rooms"].items()},
        "history": [],
    }


def restore(state, snap):
    """Replace live hero and rooms with a previously captured snapshot."""
    state["hero"] = dict(snap["hero"]) if snap["hero"] else None
    state["rooms"] = {rid: clone_room(room) for rid, room in snap["rooms"].items()}


def room_count(state):
    return len(state["rooms"])


def lookup(state, rid):
    """Return the live room record or None when it is absent."""
    return state["rooms"].get(rid)


def room_exists(state, rid):
    return rid in state["rooms"]


def all_ids(state):
    """Room identifiers sorted ascending for stable listings."""
    return sorted(state["rooms"].keys())


def can_add_room(state):
    return room_count(state) < MAX_ROOMS


def add_room(state, room):
    state["rooms"][room["id"]] = room


def remove_room(state, rid):
    """Delete a room and every opposite link that points at it."""
    if rid not in state["rooms"]:
        return False
    del state["rooms"][rid]
    for other in state["rooms"].values():
        links = other["links"]
        for index in range(len(links) - 1, -1, -1):
            if links[index] == rid:
                links.pop(index)
    return True


def linked(room, rid):
    """Predicate for an existing undirected edge."""
    for cand in room["links"]:
        if cand == rid:
            return True
    return False


def link_rooms(state, left, right):
    """Insert one undirected edge into both sorted adjacency lists."""
    first = state["rooms"][left]
    second = state["rooms"][right]
    first["links"].append(right)
    first["links"].sort()
    second["links"].append(left)
    second["links"].sort()


def link_capacity_ok(state, rid):
    room = state["rooms"][rid]
    return len(room["links"]) < MAX_LINKS
