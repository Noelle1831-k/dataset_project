"""Undo stack: pre-action snapshot capture, recording and inverse replay."""

from store import MAX_HISTORY


def capture(world):
    rows = []
    for sec in world.sectors:
        rows.append([sec["id"], sec["enemy"], sec["own"]])
    snap = {
        "gold": world.gold,
        "supply": world.supply,
        "turn": world.turn,
        "reserve": world.reserve,
        "rows": rows,
    }
    return snap


def apply(world, snap):
    world.gold = snap["gold"]
    world.supply = snap["supply"]
    world.turn = snap["turn"]
    world.reserve = snap["reserve"]
    world.sectors = []
    for row in snap["rows"]:
        world.sectors.append({"id": row[0], "enemy": row[1], "own": row[2]})


def record(world):
    """Push a full pre-action snapshot, evicting oldest beyond capacity."""
    if not world.initialized:
        return 0
    world.history.append(capture(world))
    while len(world.history) > MAX_HISTORY:
        world.history.pop(0)
    return len(world.history)


def undo(world):
    if len(world.history) == 0:
        return None
    snap = world.history.pop()
    apply(world, snap)
    return (len(world.history), world.turn)


def depth(world):
    return len(world.history)
