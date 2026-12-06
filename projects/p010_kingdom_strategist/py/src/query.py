"""Read-only filters, capacity checks and target lookup helpers."""

import store


def total_buildings(kingdom):
    """Current number of constructed buildings."""
    total = 0
    for count in kingdom.buildings:
        total += count
    return total


def unit_capacity(kingdom):
    """Army size ceiling derived from barracks count."""
    return 50 + kingdom.buildings[1] * 20


def can_afford(kingdom, costs, count):
    """Check a four-resource cost vector scaled by count."""
    if kingdom.gold < costs[0] * count:
        return False
    if kingdom.food < costs[1] * count:
        return False
    if kingdom.wood < costs[2] * count:
        return False
    if kingdom.stone < costs[3] * count:
        return False
    return True


def pay(kingdom, costs, count):
    """Deduct a validated cost vector."""
    kingdom.gold -= costs[0] * count
    kingdom.food -= costs[1] * count
    kingdom.wood -= costs[2] * count
    kingdom.stone -= costs[3] * count


def find_target(app, kid):
    """Return a capturable AI kingdom, or None for unknown/vassal ids."""
    if kid == "p" or not kid.startswith("k"):
        return None
    target = store.kingdom_by_id(app, kid)
    if target is None or target.vassal:
        return None
    return target


def capturable(app):
    """List ids of AI kingdoms still independent."""
    result = []
    for kingdom in app.kingdoms:
        if kingdom.kid != "p" and not kingdom.vassal:
            result.append(kingdom.kid)
    return result


def is_player(kingdom):
    """Player predicate used by routing checks."""
    return kingdom is not None and kingdom.kid == "p"


def unit_headcount(kingdom, unit_index):
    """Read one army slot safely."""
    if unit_index < 0 or unit_index >= len(kingdom.army):
        return 0
    return kingdom.army[unit_index]
