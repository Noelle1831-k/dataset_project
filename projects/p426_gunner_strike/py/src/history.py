"""Snapshot history: bounded push, deep restore and undo replay."""

import store

SCALAR_KEYS = (
    "init", "hp", "maxhp", "ammo", "score", "tick", "x",
    "kills", "combo", "best", "power", "armor", "ammo_up",
)


def snapshot(state):
    snap = {}
    for key in SCALAR_KEYS:
        snap[key] = state[key]
    snap["enemies"] = [dict(record) for record in state["enemies"]]
    return snap


def restore(state, snap):
    for key in SCALAR_KEYS:
        state[key] = snap[key]
    state["enemies"] = [dict(record) for record in snap["enemies"]]


def push(state):
    state["history"].append(snapshot(state))
    while len(state["history"]) > store.MAX_HISTORY:
        state["history"].pop(0)


def depth(state):
    return len(state["history"])


def undo(state):
    if len(state["history"]) == 0:
        return "ERR EMPTY"
    snap = state["history"].pop()
    restore(state, snap)
    return "UNDO {0} {1}".format(state["tick"], state["score"])
