"""Bounded undo stack that snapshots the empire before every real mutation."""

import parser
import store

MAX_UNDO = 32


def push(game):
    """Record the pre-mutation state, evicting the oldest snapshot when full."""
    stack = game["undo"]
    snapshot = store.clone(game["state"])
    stack.append(snapshot)
    if len(stack) > MAX_UNDO:
        del stack[0]
    return len(stack)


def depth(game):
    """Number of currently replayable snapshots."""
    return len(game["undo"])


def clear(game):
    """Forget every snapshot, used by INIT."""
    game["undo"] = []


def undo(game):
    """Restore the newest snapshot and report the remaining history depth."""
    state = game["state"]
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    stack = game["undo"]
    if len(stack) == 0:
        return [parser.error("NO_UNDO")]
    restored = stack.pop()
    game["state"] = restored
    return ["OK UNDO %d" % len(stack)]
