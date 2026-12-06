"""Deterministic multi-key ordering and top-K selection."""


def compare(left, right):
    """Return -1, 0, 1 for bounty desc, hp desc, id asc."""
    if left.bounty != right.bounty:
        return -1 if left.bounty > right.bounty else 1
    if left.hp != right.hp:
        return -1 if left.hp > right.hp else 1
    if left.eid < right.eid:
        return -1
    if left.eid > right.eid:
        return 1
    return 0


def rank_enemies(items):
    """Sort by bounty desc, hp desc, id asc; never mutates the input list."""
    return sorted(items, key=lambda unit: (-unit.bounty, -unit.hp, unit.eid))


def best_enemy(items):
    """Scan for the highest-ranked enemy without reordering the input."""
    best = None
    index = 0
    while index < len(items):
        if best is None or compare(items[index], best) < 0:
            best = items[index]
        index += 1
    return best


def top_ids(items, k):
    """Render the leading k enemy ids as a comma list, or a dash."""
    if len(items) == 0:
        return "-"
    picked = rank_enemies(items)
    stop = k if k < len(picked) else len(picked)
    names = []
    for pos in range(stop):
        names.append(picked[pos].eid)
    return ",".join(names)


def top_bounty(items):
    """Highest bounty in the set, zero when nothing is alive."""
    best = best_enemy(items)
    if best is None:
        return 0
    return best.bounty
