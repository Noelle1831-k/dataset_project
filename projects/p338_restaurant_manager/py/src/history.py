"""Bounded undo stack with multi-step rollback support."""

import store


def record(state, history):
    history.append(store.snapshot(state))
    if len(history) > store.MAX_HISTORY:
        history.pop(0)


def drop(history):
    if len(history) > 0:
        history.pop()


def depth(history):
    return len(history)


def peek_tick(history):
    if len(history) == 0:
        return -1
    return history[-1]["tick"]


def undo_steps(state, history, steps):
    done = 0
    while done < steps and len(history) > 0:
        snap = history.pop()
        store.restore(state, snap)
        done += 1
    if done == 0:
        return "ERR NO_UNDO"
    return "OK UNDO %d %d" % (done, state["tick"])
