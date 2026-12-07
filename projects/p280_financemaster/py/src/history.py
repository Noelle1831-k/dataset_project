"""Bounded undo stack holding pre-action snapshots and action labels."""

from store import snapshot, restore, HISTORY_LIMIT


def clear(history):
    history["entries"] = []


def new_history():
    return {"entries": []}


def record(history, label, saved):
    entries = history["entries"]
    entries.append({"label": label, "state": snapshot(saved)})
    while len(entries) > HISTORY_LIMIT:
        entries.pop(0)


def depth(history):
    return len(history["entries"])


def last_label(history):
    if not history["entries"]:
        return "-"
    return history["entries"][-1]["label"]


def undo(history, state):
    if not history["entries"]:
        return "ERR NO_HISTORY"
    entry = history["entries"].pop()
    restore(state, entry["state"])
    return "OK UNDO " + entry["label"]
