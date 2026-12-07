"""Snapshot-based undo stack with bounded depth."""

import store

MAX_UNDO = 512


def push(game):
    """Record the pre-mutation state, dropping the oldest entry when full."""
    if len(game.past) >= MAX_UNDO:
        del game.past[0]
    game.past.append(store.snapshot(game))


def depth(game):
    """Number of undo frames currently available."""
    return len(game.past)


def cmd_undo(game):
    """Pop one frame and restore the empire exactly."""
    if not game.ready:
        return "ERR STATE"
    if not game.past:
        return "ERR HISTORY"
    snap = game.past.pop()
    store.restore(game, snap)
    return "OK UNDO tick=%d credits=%d ships=%d colonies=%d" % (
        game.tick, game.credits, len(game.ships), len(game.colonies)
    )
