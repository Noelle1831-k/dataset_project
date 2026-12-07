def sort_key(pair):
    tid, rec = pair
    return (-rec["power"], tid)


def rank_territories(world):
    pairs = []
    for tid in world.ids():
        pairs.append((tid, world.items[tid]))
    pairs.sort(key=sort_key)
    return pairs


def top_territories(world, limit):
    ranked = rank_territories(world)
    out = []
    i = 0
    while i < len(ranked) and i < limit:
        out.append(ranked[i])
        i += 1
    return out


def compare_power(left, right):
    if left["power"] != right["power"]:
        return left["power"] > right["power"]
    return left["turn"] > right["turn"]


def strongest_owner(world):
    best = None
    best_total = 0
    for owner in world.owners():
        total = 0
        for tid, rec in world.items.items():
            if rec["owner"] == owner:
                total += rec["power"]
        if best is None or total > best_total:
            best = owner
            best_total = total
    return (best, best_total)
