"""Undo journal: records pre-mutation snapshots and replays them in LIFO order."""

import store


def record(state, action, pid, snapshot):
    """Snapshot is None for ADD (inverse = delete), a full copy otherwise."""
    state["history"].append({"action": action, "id": pid, "snapshot": snapshot})


def depth(state):
    return len(state["history"])


def peek(state):
    if not state["history"]:
        return None
    return state["history"][-1]


def undo(state):
    """Pop the newest journal entry and restore the catalog to its prior shape."""
    entry = peek(state)
    if entry is None:
        return None
    state["history"].pop()
    pid = entry["id"]
    snapshot = entry["snapshot"]
    if snapshot is None:
        store.drop_product(state, pid)
    else:
        store.put_product(state, pid, store.clone_product(snapshot))
    return entry
