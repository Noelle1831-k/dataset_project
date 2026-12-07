"""State transitions for room management, movement and combat."""

from parser import in_range, valid_flag, valid_id
import store
import history


def fail(code):
    return "ERR " + code


def loot_room(hero, room):
    """Hero automatically collects treasure from an undefended room."""
    hero["gold"] += room["gold"]
    room["gold"] = 0
    if room["key"] != 0:
        hero["keys"] += 1
        room["key"] = 0
    room["cleared"] = 1


def room_add(state, args):
    if len(args) != 7:
        return fail("BAD_CMD")
    rid = args[0]
    if not valid_id(rid):
        return fail("BAD_ARG")
    if not store.can_add_room(state):
        return fail("CAPACITY")
    if store.room_exists(state, rid):
        return fail("ROOM_EXISTS")
    depth = in_range(args[1], 1, 99)
    ehp = in_range(args[2], 0, 9999)
    eatk = in_range(args[3], 0, 999)
    gold = in_range(args[4], 0, 9999)
    key = valid_flag(args[5])
    hidden = valid_flag(args[6])
    if depth is None or ehp is None or eatk is None or gold is None:
        return fail("BAD_ARG")
    if key is None or hidden is None:
        return fail("BAD_ARG")
    history.push(state)
    room = store.new_room(rid, depth, ehp, eatk, gold, key, hidden)
    store.add_room(state, room)
    return "OK ROOM ADD " + rid


FIELD_BOUNDS = {
    "depth": (1, 99),
    "ehp": (0, 9999),
    "eatk": (0, 999),
    "gold": (0, 9999),
    "key": (0, 1),
    "hidden": (0, 1),
}


def room_set(state, args):
    if len(args) != 3:
        return fail("BAD_CMD")
    rid = args[0]
    if not valid_id(rid):
        return fail("BAD_ARG")
    room = store.lookup(state, rid)
    if room is None:
        return fail("ROOM_NOT_FOUND")
    field = args[1].lower()
    if field not in FIELD_BOUNDS:
        return fail("BAD_FIELD")
    low, high = FIELD_BOUNDS[field]
    value = in_range(args[2], low, high)
    if value is None:
        return fail("BAD_ARG")
    history.push(state)
    room[field] = value
    if field == "ehp":
        if value > room["emax"]:
            room["emax"] = value
        room["cleared"] = 1 if value == 0 else 0
    return "OK ROOM SET " + rid + " " + field + "=" + str(value)


def room_del(state, args):
    if len(args) != 1:
        return fail("BAD_CMD")
    rid = args[0]
    if not valid_id(rid):
        return fail("BAD_ARG")
    if not store.room_exists(state, rid):
        return fail("ROOM_NOT_FOUND")
    if state["hero"]["room"] == rid:
        return fail("HERO_PRESENT")
    history.push(state)
    store.remove_room(state, rid)
    return "OK ROOM DEL " + rid


def room_link(state, args):
    if len(args) != 2:
        return fail("BAD_CMD")
    left = args[0]
    right = args[1]
    if not valid_id(left) or not valid_id(right):
        return fail("BAD_ARG")
    if left == right:
        return fail("SELF_LINK")
    if not store.room_exists(state, left) or not store.room_exists(state, right):
        return fail("ROOM_NOT_FOUND")
    if store.linked(store.lookup(state, left), right):
        return fail("LINK_EXISTS")
    if not store.link_capacity_ok(state, left) or not store.link_capacity_ok(state, right):
        return fail("CAPACITY")
    history.push(state)
    store.link_rooms(state, left, right)
    return "OK ROOM LINK " + left + " " + right


def run_room(state, args):
    if state["hero"] is None:
        return fail("NO_INIT")
    if not state["hero"]["alive"]:
        return fail("HERO_DEAD")
    if len(args) == 0:
        return fail("BAD_CMD")
    op = args[0].upper()
    rest = args[1:]
    if op == "ADD":
        return room_add(state, rest)
    if op == "SET":
        return room_set(state, rest)
    if op == "DEL":
        return room_del(state, rest)
    if op == "LINK":
        return room_link(state, rest)
    return fail("BAD_CMD")


def reachable(state, hero, room):
    """The entrance only admits depth-1 rooms; elsewhere a link is required."""
    if hero["room"] == "entrance":
        return room["depth"] == 1
    return store.linked(store.lookup(state, hero["room"]), room["id"])


def move(state, args):
    hero = state["hero"]
    if len(args) != 1:
        return fail("BAD_CMD")
    if not hero["alive"]:
        return fail("HERO_DEAD")
    rid = args[0]
    if not valid_id(rid):
        return fail("BAD_ARG")
    if not store.room_exists(state, rid):
        return fail("ROOM_NOT_FOUND")
    if hero["room"] == rid:
        return fail("BAD_ARG")
    room = store.lookup(state, rid)
    if not reachable(state, hero, room):
        return fail("NO_LINK")
    if room["hidden"] != 0 and hero["keys"] < 1:
        return fail("LOCKED")
    history.push(state)
    if room["hidden"] != 0:
        hero["keys"] -= 1
    hero["room"] = rid
    if room["ehp"] == 0:
        loot_room(hero, room)
    line = "OK MOVE " + rid + " gold=" + str(hero["gold"])
    return line + " keys=" + str(hero["keys"]) + " hp=" + str(hero["hp"])


def fight(state, args):
    hero = state["hero"]
    if len(args) != 0:
        return fail("BAD_CMD")
    if not hero["alive"]:
        return fail("HERO_DEAD")
    if hero["room"] == "entrance":
        return fail("NOT_IN_ROOM")
    room = store.lookup(state, hero["room"])
    if room is None:
        return fail("ROOM_NOT_FOUND")
    if room["ehp"] <= 0:
        return fail("NO_ENEMY")
    history.push(state)
    rounds = 0
    while room["ehp"] > 0:
        rounds += 1
        room["ehp"] -= hero["atk"]
        if room["ehp"] <= 0:
            room["ehp"] = 0
            break
        damage = room["eatk"] - hero["def"]
        if damage < 1:
            damage = 1
        hero["hp"] -= damage
        if hero["hp"] <= 0:
            hero["hp"] = 0
            hero["alive"] = 0
            return "OK FIGHT LOSE rounds=" + str(rounds) + " hp=0"
    room["cleared"] = 1
    loot_room(hero, room)
    line = "OK FIGHT WIN rounds=" + str(rounds) + " hp=" + str(hero["hp"])
    return line + " gold=" + str(hero["gold"]) + " keys=" + str(hero["keys"])
