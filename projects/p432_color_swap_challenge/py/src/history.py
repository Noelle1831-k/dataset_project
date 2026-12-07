"""Undo stack with complete state snapshots."""

MAX_HISTORY = 1000


def push_snapshot(game, snap):
    if len(game.history) >= MAX_HISTORY:
        game.history.pop(0)
    game.history.append(snap)


def record(game):
    snap = game.snapshot()
    push_snapshot(game, snap)
    return snap


def history_depth(game):
    return len(game.history)


def last_snapshot(game):
    if not game.history:
        return None
    return game.history[-1]


def has_undo(game):
    return game.active and len(game.history) > 0


def undo(game):
    if not game.active:
        return "NOT_INITIALIZED"
    if not game.history:
        return "NO_UNDO"
    snap = game.history.pop()
    game.restore(snap)
    return None
