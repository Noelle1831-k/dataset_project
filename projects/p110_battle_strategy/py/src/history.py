"""Undo stack holding bounded full battlefield snapshots."""

MAX_HISTORY = 64


def snapshot(world):
    units = []
    for unit in world["units"]:
        units.append(dict(unit))
    return {
        "ready": world["ready"],
        "sectors": world["sectors"],
        "supply_total": world["supply_total"],
        "supply_left": world["supply_left"],
        "units": units,
    }


def restore(world, snap):
    world["ready"] = snap["ready"]
    world["sectors"] = snap["sectors"]
    world["supply_total"] = snap["supply_total"]
    world["supply_left"] = snap["supply_left"]
    units = []
    for unit in snap["units"]:
        units.append(dict(unit))
    world["units"] = units


def push(history, world):
    history.append(snapshot(world))
    while len(history) > MAX_HISTORY:
        history.pop(0)


def undo(world, history):
    if len(history) == 0:
        return None
    snap = history.pop()
    restore(world, snap)
    return len(history)
