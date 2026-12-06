"""Bounded undo stack with inverse replay of complete game snapshots."""

from store import restore, snapshot

CAPACITY = 2048


def push(game):
    if len(game.history) >= CAPACITY:
        del game.history[0]
    game.history.append(snapshot(game))


def depth(game):
    return len(game.history)


def has_snapshot(game):
    return len(game.history) > 0


def undo(game):
    if not has_snapshot(game):
        return False
    saved = game.history.pop()
    restore(game, saved)
    return True


def clear(game):
    if not game.history:
        return
    game.history.clear()
