"""Bounded undo stack: snapshot capture, replay and history discard."""

from store import Building

MAX_HISTORY = 32


def snapshot(kingdom, label):
    """Freeze every mutable field plus a deep copy of the building rows."""
    rows = []
    for building in kingdom.buildings:
        rows.append(
            (
                building.name,
                building.kind,
                building.level,
                building.inv_gold,
                building.inv_food,
                building.inv_stone,
            )
        )
    return (
        label,
        kingdom.tick,
        kingdom.gold,
        kingdom.food,
        kingdom.stone,
        kingdom.prestige,
        kingdom.defense,
        kingdom.army,
        rows,
    )


def capture(kingdom, label):
    """Record the pre-command state, dropping the oldest entry past the cap."""
    kingdom.history.append(snapshot(kingdom, label))
    while len(kingdom.history) > MAX_HISTORY:
        kingdom.history.pop(0)


def drop_last(kingdom):
    if kingdom.history:
        kingdom.history.pop()


def restore(kingdom, snap):
    """Rebuild the live state from a previously captured snapshot."""
    kingdom.tick = snap[1]
    kingdom.gold = snap[2]
    kingdom.food = snap[3]
    kingdom.stone = snap[4]
    kingdom.prestige = snap[5]
    kingdom.defense = snap[6]
    kingdom.army = snap[7]
    kingdom.buildings = []
    for row in snap[8]:
        kingdom.buildings.append(Building(row[0], row[1], row[2], row[3], row[4], row[5]))


def undo(kingdom):
    """Roll back one state change; returns the reverted command or None."""
    if not kingdom.history:
        return None
    snap = kingdom.history.pop()
    restore(kingdom, snap)
    return snap[0]


def depth(kingdom):
    return len(kingdom.history)
