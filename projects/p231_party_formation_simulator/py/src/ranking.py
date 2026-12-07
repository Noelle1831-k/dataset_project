"""Exact k-subset formation search over the role synergy matrix."""

from parser import role_index

SYNERGY = [
    [0, 6, 2, -3, 4],
    [6, 0, 3, 5, 7],
    [2, 3, 0, 4, -2],
    [-3, 5, 4, 0, 3],
    [4, 7, -2, 3, 0],
]

COVER_BONUS = 25
DUP_PENALTY = 10


def metric_value(hero, metric):
    if metric == "atk":
        return hero.atk
    if metric == "defn":
        return hero.dfn
    if metric == "util":
        return hero.util
    return hero.total()


def popcount(mask):
    count = 0
    bits = mask
    while bits > 0:
        count += bits & 1
        bits >>= 1
    return count


def breakdown(heroes):
    """Score one formation and expose every additive component."""
    stats = 0
    mask = 0
    counts = [0, 0, 0, 0, 0]
    for hero in heroes:
        stats += hero.atk + hero.dfn + hero.util
        idx = role_index(hero.role)
        if idx >= 0:
            mask |= 1 << idx
            counts[idx] += 1
    synergy = 0
    i = 0
    while i < len(heroes):
        ri = role_index(heroes[i].role)
        j = i + 1
        while j < len(heroes):
            rj = role_index(heroes[j].role)
            if ri >= 0 and rj >= 0:
                synergy += SYNERGY[ri][rj]
            j += 1
        i += 1
    penalty = 0
    for cnt in counts:
        if cnt > 1:
            penalty += cnt * (cnt - 1) // 2
    distinct = popcount(mask)
    cover = COVER_BONUS * distinct
    score = stats + cover + synergy - DUP_PENALTY * penalty
    return {
        "score": score,
        "stats": stats,
        "cover": cover,
        "distinct": distinct,
        "synergy": synergy,
        "penalty": penalty,
    }


def best_formation(store, k):
    """Enumerate every k-subset and keep the best (score, then id order)."""
    heroes = store.sorted_heroes()
    n = len(heroes)
    if n < k:
        return None
    best = None
    mask = 1
    limit = 1 << n
    while mask < limit:
        if popcount(mask) != k:
            mask += 1
            continue
        chosen = []
        idx = 0
        while idx < n:
            if mask & (1 << idx):
                chosen.append(heroes[idx])
            idx += 1
        info = breakdown(chosen)
        ids = [hero.hid for hero in chosen]
        if best is None or info["score"] > best[1]["score"]:
            best = (ids, info)
        elif info["score"] == best[1]["score"] and ids < best[0]:
            best = (ids, info)
        mask += 1
    return best

