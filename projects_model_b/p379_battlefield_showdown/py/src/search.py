"""Predicate filtering, stable sorting and top-K ranking."""
import domain

SORT_KEYS = ("ID", "HP", "DAMAGE", "KILLS", "ARMOR", "SCORE")


def matches(unit, team, status, weapon, min_hp):
    """Apply the optional UNITS query predicates conjunctively."""
    if team is not None and unit.team != team:
        return False
    if status is not None and unit.status != status:
        return False
    if weapon is not None and unit.weapon != weapon:
        return False
    if min_hp is not None and unit.hp < min_hp:
        return False
    return True


def filter_units(units, team=None, status=None, weapon=None, min_hp=None):
    """Scan a roster and retain all matching combatants."""
    kept = []
    for unit in units:
        if matches(unit, team, status, weapon, min_hp):
            kept.append(unit)
    return kept


def _sort_value(unit, key):
    if key == "HP":
        return unit.hp
    if key == "DAMAGE":
        return unit.damage
    if key == "KILLS":
        return unit.kills
    if key == "ARMOR":
        return unit.armor
    if key == "SCORE":
        return unit.score()
    return unit.callsign


def sort_units(units, key="ID", descending=False):
    """Sort with callsign ascending as the deterministic secondary key."""
    if key == "ID":
        return sorted(units, key=lambda unit: unit.callsign,
                      reverse=descending)
    ordered = sorted(units, key=lambda unit: unit.callsign)
    return sorted(ordered, key=lambda unit: _sort_value(unit, key),
                  reverse=descending)


def rank_units(units, metric="DAMAGE", limit=5):
    """Return descending metric ranks, resolving ties by callsign."""
    key = metric if metric in SORT_KEYS else "DAMAGE"
    ordered = sorted(units, key=lambda unit: (-_sort_value(unit, key),
                                              unit.callsign))
    return ordered[:limit]


def metric_value(unit, metric):
    """Expose the numeric value of a report metric."""
    return _sort_value(unit, metric if metric in SORT_KEYS else "DAMAGE")
