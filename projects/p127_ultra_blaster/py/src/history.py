"""Bounded undo stack with snapshot recording and inverse replay."""

import store

MAX_HISTORY = 256


def record(hist, state):
    snap = store.snapshot(state)
    hist.append(snap)
    while len(hist) > MAX_HISTORY:
        hist.pop(0)


def depth(hist):
    return len(hist)


def undo(hist, state):
    if len(hist) == 0:
        return "ERR EMPTY"
    snap = hist.pop()
    store.restore(state, snap)
    return "OK UNDO {}".format(state["tick"])


def clear(hist):
    while len(hist) > 0:
        hist.pop()


def peek_tick(hist):
    if len(hist) == 0:
        return None
    return hist[-1]["tick"]
