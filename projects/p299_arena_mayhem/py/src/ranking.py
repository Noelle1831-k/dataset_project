"""Deterministic multi-key ranking and weapon-leader selection."""

LIVING_FIRST = 0
DEAD_LAST = 1


def rank_key(fighter):
    status = LIVING_FIRST if fighter["alive"] else DEAD_LAST
    return (status, -fighter["kills"], -fighter["hp"], fighter["id"])


def ranked_fighters(fighters):
    return sorted(fighters, key=rank_key)


def top_k(fighters, limit):
    ordered = ranked_fighters(fighters)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def weapon_leader(arena):
    counts = {}
    for f in arena.living():
        name = f["weapon"]
        counts[name] = counts.get(name, 0) + 1
    best = "NONE"
    best_count = 0
    for name in sorted(counts.keys()):
        if counts[name] > best_count:
            best = name
            best_count = counts[name]
    return best
