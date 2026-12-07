"""Undo stack: world snapshots, recording and inverse replay."""

from store import MAX_HISTORY, clone_cars


def snapshot(world):
    return {"tick": world["tick"], "cars": clone_cars(world["cars"])}


def record(world):
    stack = world["history"]
    stack.append(snapshot(world))
    extra = len(stack) - MAX_HISTORY
    while extra > 0:
        del stack[0]
        extra -= 1
    return len(stack)


def restore(world, snap):
    world["tick"] = snap["tick"]
    world["cars"] = clone_cars(snap["cars"])
    return world


def depth(world):
    return len(world["history"])


def undo(world, k):
    stack = world["history"]
    if len(stack) == 0:
        return "UNDO_EMPTY"
    if k < 1 or k > len(stack):
        return "BAD_ARGS"
    replay = None
    for _ in range(k):
        replay = stack.pop()
        restore(world, replay)
    return None


def clear(world):
    world["history"] = []
