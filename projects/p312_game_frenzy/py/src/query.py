"""Filtering, range scans and predicate matching over the fighter list."""

MODE_ALL = "all"
MODE_ALIVE = "alive"
MODE_DEAD = "dead"
MODE_HP = "hp"


def known_mode(mode):
    return mode in (MODE_ALL, MODE_ALIVE, MODE_DEAD, MODE_HP)


def match(fighter, mode, low, high):
    if mode == MODE_ALIVE:
        return fighter.alive
    if mode == MODE_DEAD:
        return not fighter.alive
    if mode == MODE_HP:
        return low <= fighter.hp <= high
    return True


def collect(world, mode, low, high):
    hits = []
    for fighter in world.fighters:
        if not match(fighter, mode, low, high):
            continue
        hits.append(fighter.fid)
    hits.sort()
    return hits


def scan(world, mode, low, high):
    ids = collect(world, mode, low, high)
    if not ids:
        return "OK QUERY 0"
    return "OK QUERY %d %s" % (len(ids), " ".join(ids))
