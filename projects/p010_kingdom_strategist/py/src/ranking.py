"""Deterministic multi-key ranking and score composition."""

import store


def score(kingdom):
    """Composite power score, halved for vassal kingdoms."""
    army = 0
    for index in range(4):
        army += kingdom.army[index] * store.UNIT_ATK[index]
    buildings = 0
    for index in range(5):
        buildings += kingdom.buildings[index] * store.BUILD_SCORE[index]
    resources = (kingdom.gold + kingdom.food + kingdom.wood + kingdom.stone) // 10
    total = army + buildings + resources + kingdom.lands * 50
    if kingdom.vassal:
        total //= 2
    return total


def order(app):
    """Return kingdoms sorted by score descending, then id ascending."""
    entries = []
    for kingdom in app.kingdoms:
        entries.append((score(kingdom), kingdom.kid, kingdom))
    entries.sort(key=lambda entry: (-entry[0], entry[1]))
    result = []
    for entry in entries:
        result.append(entry[2])
    return result


def standing(app, kid):
    """One-based rank position of a kingdom id."""
    position = 1
    for kingdom in order(app):
        if kingdom.kid == kid:
            return position
        position += 1
    return 0


def top_k(app, limit):
    """First limit kingdoms in rank order."""
    ranked = order(app)
    if limit >= len(ranked):
        return ranked
    return ranked[:limit]
