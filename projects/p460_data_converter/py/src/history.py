"""Bounded snapshot stack with clamped multi-step rollback."""
from parser import parse_k
from store import MAX_HISTORY, clone_ds


def push(store):
    """Copy every dataset before a successful mutation is applied."""
    snap = {}
    for name, ds in store["datasets"].items():
        snap[name] = clone_ds(ds)
    stack = store["history"]
    stack.append(snap)
    if len(stack) > MAX_HISTORY:
        del stack[0]


def cmd_undo(store, args):
    if len(args) > 1:
        return "ERR SYNTAX"
    steps = 1 if not args else parse_k(args[0])
    if steps is None:
        return "ERR BAD_ARG"
    stack = store["history"]
    if steps == 0:
        return "OK UNDO 0 {}".format(len(stack))
    if not stack:
        return "ERR NO_HISTORY"
    applied = min(steps, len(stack))
    for _ in range(applied):
        store["datasets"] = stack.pop()
    return "OK UNDO {} {}".format(applied, len(stack))
