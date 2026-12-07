"""Undo stack facade: snapshot recording, rollback and rollback formatting."""

from parser import arity_ok
from store import RaceState


def record(state, label):
    state.capture(label)


def discard(state):
    if state.undo:
        state.undo.pop()
        return True
    return False


def depth(state):
    return len(state.undo)


def apply_undo(state, args):
    if not arity_ok(args, 0):
        return "ERR ARGS"
    label = state.restore()
    if label is None:
        return "ERR UNDO"
    return "OK UNDO %s" % label


def replay_label(state, index):
    if index < 0 or index >= len(state.undo):
        return "-"
    return state.undo[index].label
