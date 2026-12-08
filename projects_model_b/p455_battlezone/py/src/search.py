"""Predicate filtering, range scans and deterministic sorting."""


def filter_tanks(tanks, kind, alive_only):
    """Return matching tanks ordered by identifier."""
    rows = []
    for tank in tanks:
        if alive_only and not tank.alive:
            continue
        if kind is not None and tank.kind != kind:
            continue
        rows.append(tank)
    rows.sort(key=lambda tank: tank.ident)
    return rows


def rank_key(tank):
    """Multi-key leaderboard ordering: kills, score, hp, then id."""
    return (-tank.kills, -tank.score, -tank.hp, tank.ident)


def rank_tanks(tanks, top):
    """Select the top-K tanks after a total deterministic sort."""
    ordered = sorted(tanks, key=rank_key)
    return ordered[:top]


def nearest(tanks, x, y):
    """Find the nearest living tank for deterministic target scans."""
    candidates = [tank for tank in tanks if tank.alive]
    if not candidates:
        return None
    return min(candidates,
               key=lambda tank: (abs(tank.x - x) + abs(tank.y - y), tank.ident))
