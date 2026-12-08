"""Predicate filtering, sorted leaderboards, and party enumeration."""

from domain import ROLE_ORDER, score_of


def filter_entries(registry, role, min_power, max_cost):
    """Return matching classes in ascending identifier order."""
    matches = []
    for entry in registry.all_items():
        if role != "ALL" and entry.role != role:
            continue
        if entry.power < min_power or entry.cost > max_cost:
            continue
        matches.append(entry)
    return matches


def leaderboard_entries(registry, limit):
    """Return the top classes by score, breaking ties by id."""
    ranked = registry.all_items()
    ranked.sort(key=lambda entry: (-score_of(entry), entry.id))
    return ranked[:limit]


def candidate_pool(registry, role):
    """Choose at most four strongest candidates for one role."""
    pool = [entry for entry in registry.all_items() if entry.role == role]
    pool.sort(key=lambda entry: (-score_of(entry), entry.cost, entry.id))
    return pool[:4]


def recommend_party(registry, budget):
    """Enumerate a bounded role-balanced party and return its winner."""
    pools = [candidate_pool(registry, role) for role in ROLE_ORDER]
    best = None
    for tank in pools[0] or [None]:
        for heal in pools[1] or [None]:
            for dps in pools[2] or [None]:
                for support in pools[3] or [None]:
                    members = [item for item in (tank, heal, dps, support) if item is not None]
                    if not members:
                        continue
                    cost = sum(entry.cost for entry in members)
                    if cost > budget:
                        continue
                    value = sum(score_of(entry) for entry in members)
                    value += 50 * len(members)
                    if len(members) == 4:
                        value += 300
                    ids = tuple(entry.id for entry in members)
                    key = (-value, cost, ids)
                    if best is None or key < best[0]:
                        best = (key, value, cost, members)
    if best is None:
        return None
    return best[1], best[2], best[3]
