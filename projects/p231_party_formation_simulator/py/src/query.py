"""Filtering, range scans, id lookup and top-k listing."""
from parser import MAX_HEROES, parse_int, valid_id, valid_metric, valid_role
from ranking import metric_value


def format_hero(hero):
    return "%s %s %d %d %d %s" % (hero.hid, hero.role, hero.atk, hero.dfn, hero.util, hero.name)


def listing(arr):
    lines = ["LIST %d" % len(arr)]
    for hero in arr:
        lines.append(format_hero(hero))
    return lines


def query_all(store):
    return listing(store.sorted_heroes())


def query_role(store, role):
    arr = []
    for hero in store.sorted_heroes():
        if hero.role == role:
            arr.append(hero)
    return listing(arr)


def query_range(store, low, high):
    arr = []
    for hero in store.sorted_heroes():
        total = hero.total()
        if total >= low and total <= high:
            arr.append(hero)
    return listing(arr)


def query_id(store, hid):
    hero = store.find(hid)
    if hero is None:
        return ["ERR NOENT"]
    return ["HERO " + format_hero(hero)]


def query_top(store, k, metric):
    arr = store.sorted_heroes()
    arr.sort(key=lambda hero: (-metric_value(hero, metric), hero.hid))
    if k < len(arr):
        arr = arr[:k]
    lines = ["TOP %s %d" % (metric, len(arr))]
    for hero in arr:
        lines.append("%s %d" % (hero.hid, metric_value(hero, metric)))
    return lines


def query_command(store, args):
    """Dispatch the QUERY family; args excludes the verb itself."""
    if not args:
        return ["ERR ARGS"]
    sub = args[0]
    if sub == "ALL":
        if len(args) != 1:
            return ["ERR ARGS"]
        return query_all(store)
    if sub == "ROLE":
        if len(args) != 2:
            return ["ERR ARGS"]
        if not valid_role(args[1]):
            return ["ERR ROLE"]
        return query_role(store, args[1])
    if sub == "RANGE":
        if len(args) != 3:
            return ["ERR ARGS"]
        ok_lo, low = parse_int(args[1])
        ok_hi, high = parse_int(args[2])
        if not (ok_lo and ok_hi):
            return ["ERR RANGE"]
        if low < 0 or high < 0 or low > high:
            return ["ERR RANGE"]
        return query_range(store, low, high)
    if sub == "TOP":
        if len(args) != 3:
            return ["ERR ARGS"]
        ok_k, k = parse_int(args[1])
        if not ok_k or k < 1 or k > MAX_HEROES:
            return ["ERR K"]
        if not valid_metric(args[2]):
            return ["ERR ARGS"]
        return query_top(store, k, args[2])
    if sub == "ID":
        if len(args) != 2:
            return ["ERR ARGS"]
        if not valid_id(args[1]):
            return ["ERR ID"]
        return query_id(store, args[1])
    return ["ERR CMD"]
