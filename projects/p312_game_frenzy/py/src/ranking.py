"""Deterministic multi-key ordering: score descending, then id ascending."""


def order_key(fighter):
    return (-fighter.score, fighter.fid)


def ordered(world):
    return sorted(world.fighters, key=order_key)


def top(world, limit):
    rows = ordered(world)
    count = 0
    picked = []
    while count < len(rows) and count < limit:
        rows_entry = rows[count]
        picked.append("%s:%d" % (rows_entry.fid, rows_entry.score))
        count += 1
    return picked


def run(world, limit):
    picked = top(world, limit)
    if not picked:
        return "OK RANK 0"
    return "OK RANK %d %s" % (len(picked), " ".join(picked))


def best_score(world):
    best = 0
    for fighter in world.fighters:
        if fighter.score > best:
            best = fighter.score
    return best
