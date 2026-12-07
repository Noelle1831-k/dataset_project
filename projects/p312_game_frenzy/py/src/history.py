"""Snapshot stack, action recording and inverse state replay."""

MAX_SNAPSHOTS = 48


def capture(world):
    fighters = []
    for fighter in world.fighters:
        fighters.append(fighter.copy())
    return {
        "fighters": fighters,
        "points": world.points,
        "unlocked": list(world.unlocked),
        "count": len(fighters),
    }


def push(world):
    if len(world.snapshots) >= MAX_SNAPSHOTS:
        world.snapshots.pop(0)
    world.snapshots.append(capture(world))


def depth(world):
    return len(world.snapshots)


def restore(world, snapshot):
    world.fighters = snapshot["fighters"]
    world.points = snapshot["points"]
    world.unlocked = list(snapshot["unlocked"])


def undo(world, steps):
    applied = 0
    while applied < steps and world.snapshots:
        snapshot = world.snapshots.pop()
        restore(world, snapshot)
        applied += 1
    return applied


def run(world, steps):
    applied = undo(world, steps)
    return "OK UNDO %d" % applied
