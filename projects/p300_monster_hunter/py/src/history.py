"""Undo history: bounded snapshot capture and inverse full-state replay."""

from store import MAX_UNDO, clone_roster


def capture(world):
    """Freeze roster plus every counter that mutations may change."""
    return {
        "roster": clone_roster(world),
        "total_reward": world.total_reward,
        "total_damage": world.total_damage,
        "tracks": world.tracks,
        "hunted": world.hunted,
        "escaped": world.escaped,
    }


def restore(world, snapshot):
    """Replay a snapshot; identity fields and undo counters stay live."""
    world.roster = [dict(mon) for mon in snapshot["roster"]]
    world.total_reward = snapshot["total_reward"]
    world.total_damage = snapshot["total_damage"]
    world.tracks = snapshot["tracks"]
    world.hunted = snapshot["hunted"]
    world.escaped = snapshot["escaped"]


def record(world):
    """Push a pre-mutation snapshot, evicting the oldest past the cap."""
    world.history.append(capture(world))
    if len(world.history) > MAX_UNDO:
        world.history.pop(0)
    return len(world.history)


def rollback(world, steps):
    """Undo up to steps transitions and report how many were replayed."""
    popped = 0
    while popped < steps and len(world.history) > 0:
        snapshot = world.history.pop()
        restore(world, snapshot)
        popped += 1

    if popped > 0:
        world.undos += popped
    return ["OK UNDO %d" % popped]

