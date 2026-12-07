"""Snapshot stack used for transactional mutation and rollback."""

from store import MAX_HISTORY


def available(game):
    return len(game.history)


def trim(game):
    overflow = len(game.history) - MAX_HISTORY
    while overflow > 0:
        game.history.pop(0)
        overflow -= 1
    return len(game.history)


def record(game):
    snapshot = game.snapshot()
    game.history.append(snapshot)
    trim(game)
    return len(game.history)


def can_undo(game, steps):
    if steps < 1 or steps > MAX_HISTORY:
        return False
    return available(game) >= steps


def undo(game, steps):
    if not can_undo(game, steps):
        return False
    snapshot = None
    for _ in range(steps):
        snapshot = game.history.pop()
    game.restore(snapshot)
    return True
