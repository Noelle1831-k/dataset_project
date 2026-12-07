"""Bounded snapshot stack that powers single-step rollback."""
from store import clone_state

MAX_DEPTH = 64


def push(history, state):
    history.append(clone_state(state))
    while len(history) > MAX_DEPTH:
        del history[0]
    return len(history)


def pop(history):
    if not history:
        return None
    return history.pop()


def depth(history):
    return len(history)


def has_snapshot(history):
    return len(history) > 0


def restore(state, snapshot):
    if snapshot is None:
        return False
    state["cars"] = snapshot["cars"]
    state["results"] = snapshot["results"]
    state["seq"] = snapshot["seq"]
    return True


def rewind(history, state):
    return restore(state, pop(history))
