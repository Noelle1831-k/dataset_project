"""Deterministic multi-key ordering and top-K selection."""


def order_by_id(aliens):
    ordered = sorted(aliens, key=lambda alien: alien.ident)
    return ordered


def rank_top(aliens, limit):
    ordered = sorted(
        aliens,
        key=lambda alien: (-alien.threat, alien.distance, alien.ident),
    )
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def threat_band(alien):
    value = alien.threat
    if value >= 80:
        return 4
    if value >= 50:
        return 3
    if value >= 25:
        return 2
    return 1


def highest_threat(aliens):
    best = 0
    for alien in aliens:
        if alien.threat > best:
            best = alien.threat
    return best
