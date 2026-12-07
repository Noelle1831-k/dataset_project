"""Undo stack: record pre-mutation snapshots and replay them."""

import store

MAX_HISTORY = 16


def record(state, label):
    entry = {"label": label, "state": store.snapshot(state)}
    state["history"].append(entry)
    if len(state["history"]) > MAX_HISTORY:
        state["history"].pop(0)


def undo(state):
    if len(state["history"]) == 0:
        return "ERR NO_UNDO"
    entry = state["history"].pop()
    store.restore(state, entry["state"])
    depth = len(state["history"])
    return "OK UNDO " + str(depth)


def depth(state):
    return len(state["history"])


def last_label(state):
    if not state["history"]:
        return "-"
    return state["history"][-1]["label"]
