"""Create, update and delete transitions with full validation."""
from parser import MAX_HEROES, parse_int, stat_ok, valid_id, valid_name, valid_role
from store import Hero


def add_hero(store, history, args):
    if len(args) != 6:
        return ["ERR ARGS"]
    hid = args[0]
    role = args[1]
    if not valid_id(hid):
        return ["ERR ID"]
    if not valid_role(role):
        return ["ERR ROLE"]
    ok_a, atk = parse_int(args[2])
    ok_d, dfn = parse_int(args[3])
    ok_u, util = parse_int(args[4])
    if not (ok_a and ok_d and ok_u):
        return ["ERR STAT"]
    if not (stat_ok(atk) and stat_ok(dfn) and stat_ok(util)):
        return ["ERR STAT"]
    if not valid_name(args[5]):
        return ["ERR NAME"]
    if store.find(hid) is not None:
        return ["ERR DUP"]
    if store.count() >= MAX_HEROES:
        return ["ERR FULL"]
    history.record(store)
    store.add(Hero(hid, role, atk, dfn, util, args[5]))
    return ["OK ADD " + hid]


def update_hero(store, history, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    hid = args[0]
    field = args[1]
    value = args[2]
    if not valid_id(hid):
        return ["ERR ID"]
    hero = store.find(hid)
    if hero is None:
        return ["ERR NOENT"]
    if field == "role":
        if not valid_role(value):
            return ["ERR ROLE"]
        history.record(store)
        hero.role = value
    elif field == "name":
        if not valid_name(value):
            return ["ERR NAME"]
        history.record(store)
        hero.name = value
    elif field == "atk" or field == "defn" or field == "util":
        ok, number = parse_int(value)
        if not ok or not stat_ok(number):
            return ["ERR STAT"]
        history.record(store)
        if field == "atk":
            hero.atk = number
        elif field == "defn":
            hero.dfn = number
        else:
            hero.util = number
    else:
        return ["ERR FIELD"]
    store.clear_formation()
    return ["OK UPD " + hid + " " + field]


def delete_hero(store, history, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    hid = args[0]
    if not valid_id(hid):
        return ["ERR ID"]
    if store.find(hid) is None:
        return ["ERR NOENT"]
    history.record(store)
    store.remove(hid)
    return ["OK DEL " + hid]
