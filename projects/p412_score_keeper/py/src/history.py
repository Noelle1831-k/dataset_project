"""Undo stack: rolling back trailing scoring events."""

from parser import parse_int
import store


def parse_count(args):
    """Return (ok, count) honoring the optional single count argument."""
    if len(args) == 0:
        return True, 1
    if len(args) > 1:
        return False, 0
    value = parse_int(args[0])
    if value is None or value < 1 or value > 1000:
        return False, 0
    return True, value


def handle_undo(state, args):
    if not state["active"]:
        return ["ERR STATE"]
    ok, count = parse_count(args)
    if not ok:
        if len(args) > 1:
            return ["ERR UNDO_ARGS"]
        return ["ERR UNDO_RANGE"]
    removed = store.undo_events(state, count)
    remaining = len(state["events"])
    return ["OK UNDO n=%d left=%d" % (removed, remaining)]
