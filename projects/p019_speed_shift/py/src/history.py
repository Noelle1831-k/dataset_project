"""Bounded undo stack holding full engine snapshots before each mutation."""

from parser import CliError
import store

MAX_HISTORY = 1024


def record(engine, kind, ident):
    """Push a pre-mutation snapshot; drop the oldest entry when saturated."""
    entry = {"kind": kind, "id": ident, "snap": store.snapshot(engine)}
    if len(engine["history"]) >= MAX_HISTORY:
        engine["history"].pop(0)
    engine["history"].append(entry)


def depth(engine):
    """Number of undoable mutations currently stacked."""
    return len(engine["history"])


def undo(engine):
    """Pop the newest snapshot, restore it and return the undone label."""
    if len(engine["history"]) == 0:
        return None
    entry = engine["history"].pop()
    store.restore(engine, entry["snap"])
    return entry["kind"], entry["id"]


def undo_command(engine, tokens):
    """Handle UNDO and report which mutation was reverted."""
    if len(tokens) > 1:
        raise CliError("EXTRA_ARGS")
    result = undo(engine)
    if result is None:
        raise CliError("EMPTY_HISTORY")
    return ["OK UNDO " + result[0] + " " + result[1] + " depth=" + str(depth(engine))]
