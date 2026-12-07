"""Bounded undo stack holding deep snapshots of the whole engine state."""

import store as st

LIMIT = 100


def new_history():
    return {"snaps": [], "dropped": 0}


def depth(hist):
    return len(hist["snaps"])


def push(store, hist):
    while depth(hist) >= LIMIT:
        hist["snaps"].pop(0)
        hist["dropped"] += 1
    hist["snaps"].append(st.snapshot(store))
    return depth(hist)


def cmd_undo(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    if not hist["snaps"]:
        return ["ERR EMPTY"]
    snap = hist["snaps"].pop()
    st.restore(store, snap)
    return ["OK UNDO %d" % depth(hist)]
