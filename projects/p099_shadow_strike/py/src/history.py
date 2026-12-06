"""Undo snapshots for reversible mission transitions."""

from store import copy_target
from parser import CommandError

MAX_HISTORY = 128


def capture(state):
    """Build a detached snapshot of the complete mission state."""
    targets = {}
    for tid, target in state.targets.items():
        targets[tid] = copy_target(target)
    return {
        "targets": targets,
        "score": state.score,
        "alert": state.alert,
        "turn": state.turn,
        "combo": state.combo,
    }


def push(history, state):
    """Record the current state, retaining the newest bounded window."""
    history.append(capture(state))
    if len(history) > MAX_HISTORY:
        del history[0]


def undo(history, state):
    """Restore the newest snapshot and return the remaining depth."""
    if not history:
        raise CommandError("NO_HISTORY")
    snap = history.pop()
    state.targets = snap["targets"]
    state.score = snap["score"]
    state.alert = snap["alert"]
    state.turn = snap["turn"]
    state.combo = snap["combo"]
    return len(history)


def clear(history):
    """Drop all pending rollback points."""
    history.clear()
