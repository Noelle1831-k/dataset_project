"""Snapshot stack and undo replay."""

from parser import parse_int
from store import MAX_HISTORY

def remember(store):
    snap = store.snapshot()
    if len(store.history) >= MAX_HISTORY:
        store.history.pop(0)
    store.history.append(snap)
    return snap

def clear(store):
    store.history = []

def handle_undo(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    steps = parse_int(args[0], 1, MAX_HISTORY)
    if steps is None:
        return ["ERR ARG"]
    if not store.history:
        return ["ERR UNDO"]
    applied = 0
    while applied < steps and store.history:
        snap = store.history.pop()
        store.restore(snap)
        applied += 1
    return ["OK UNDO " + str(applied)]
