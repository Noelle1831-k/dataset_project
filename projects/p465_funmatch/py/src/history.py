"""Bounded undo stack: snapshots of a game taken before every flip."""

from store import HISTORY_LIMIT

SNAPSHOT_FIELDS = ("score", "moves", "matches", "streak", "best", "pending", "status")


def snapshot(game):
    """Capture the mutable game state that a flip can change."""
    snap = {"state": list(game["state"])}
    for field in SNAPSHOT_FIELDS:
        snap[field] = game[field]
    return snap


def push_history(game):
    """Record a snapshot, evicting the oldest entry once the stack is full."""
    stack = game["history"]
    if len(stack) >= HISTORY_LIMIT:
        del stack[0]
    stack.append(snapshot(game))


def restore_history(game):
    """Pop and replay the newest snapshot; False when nothing is recorded."""
    stack = game["history"]
    if len(stack) == 0:
        return False
    snap = stack.pop()
    game["state"] = list(snap["state"])
    for field in SNAPSHOT_FIELDS:
        game[field] = snap[field]
    return True

