"""Read-only queries: kingdom detail lines, listings and terrain filters."""

from store import TERRAINS


def detail_line(kingdom):
    flag = "YES" if kingdom.alive else "NO"
    text = "STATE %s %s %s %d %d %d %d %d %d %d %d %d"
    return text % (kingdom.id, kingdom.name, flag, kingdom.gold, kingdom.food,
                   kingdom.wood, kingdom.army, kingdom.farms, kingdom.mines,
                   kingdom.mills, kingdom.barracks, kingdom.score())


def state(store, kid):
    if kid is not None:
        kingdom = store.get(kid)
        if kingdom is None:
            return "ERR NOTFOUND"
        return detail_line(kingdom)
    ids = store.all_ids()
    head = "LIST %d" % len(ids)
    for item in ids:
        head += " " + item
    return head


def terrain_counts(store):
    counts = {}
    for name in TERRAINS:
        counts[name] = 0
    for kid in store.all_ids():
        kingdom = store.get(kid)
        if kingdom.alive:
            counts[kingdom.terrain] += 1
    return counts


def richest(store, key):
    best = None
    for kid in store.all_ids():
        kingdom = store.get(kid)
        if not kingdom.alive:
            continue
        value = getattr(kingdom, key)
        if best is None or value > best[0]:
            best = (value, kid)
    return best
