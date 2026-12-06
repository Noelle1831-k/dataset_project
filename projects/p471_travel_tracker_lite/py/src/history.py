"""Bounded snapshot stack used for multi-step rollback."""

from store import clone_trip

MAX_HIST = 64


def hist_push(store, label):
    """Record the pre-state of a mutating action; oldest entry ages out."""
    stack = store["stack"]
    snap = {"label": label, "trips": [clone_trip(trip) for trip in store["trips"]]}
    if len(stack) >= MAX_HIST:
        del stack[0]
    stack.append(snap)
    return True


def hist_depth(store):
    return len(store["stack"])


def hist_labels(store):
    """Diagnostic view of the stack, oldest first."""
    return [snap["label"] for snap in store["stack"]]


def hist_undo(store, steps):
    """Pop *steps* snapshots and restore the earliest popped one."""
    stack = store["stack"]
    if steps < 1:
        return "UNDO"
    if steps > len(stack):
        return "UNDO"
    snap = None
    for _ in range(steps):
        snap = stack.pop()
    store["trips"] = [clone_trip(trip) for trip in snap["trips"]]
    return None


def hist_clear(store):
    store["stack"] = []
    return 0
