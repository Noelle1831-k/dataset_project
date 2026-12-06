"""Undo stack: deep snapshots, bounded retention and state replay."""

import store

MAX_HISTORY = 64


def clone_kingdom(kingdom):
    """Copy every mutable field of one kingdom."""
    copy = store.Kingdom(kingdom.kid)
    copy.gold = kingdom.gold
    copy.food = kingdom.food
    copy.wood = kingdom.wood
    copy.stone = kingdom.stone
    copy.army = list(kingdom.army)
    copy.buildings = list(kingdom.buildings)
    copy.lands = kingdom.lands
    copy.terrain = kingdom.terrain
    copy.vassal = kingdom.vassal
    return copy


def snapshot(app):
    """Capture the complete world before a successful mutation."""
    kingdoms = [clone_kingdom(kingdom) for kingdom in app.kingdoms]
    entry = (app.tick, kingdoms)
    if len(app.history) >= MAX_HISTORY:
        del app.history[0]
    app.history.append(entry)


def undo(app):
    """Restore the newest snapshot; False when the stack is empty."""
    if not app.history:
        return False
    tick, kingdoms = app.history.pop()
    app.tick = tick
    app.kingdoms = kingdoms
    return True


def clear(app):
    """Drop all snapshots, used by INIT."""
    app.history.clear()


def depth(app):
    """Number of restorable snapshots."""
    return len(app.history)
