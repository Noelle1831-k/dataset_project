"""Deterministic multi-key ordering and top-K reporting."""

from parser import in_range, parse_int, valid_kind
import store


def rank_key(shape):
    """Area descending, then lexicographically ascending id."""
    return (-shape["area"], shape["id"])


def ordered(state, kind=None):
    """Return all eligible shapes in canonical ranking order."""
    rows = list(state["shapes"])
    if kind is not None:
        rows = [shape for shape in rows if shape["kind"] == kind]
    rows.sort(key=rank_key)
    return rows


def cmd_rank(state, toks):
    """Handle REPORT RANK K [KIND]."""
    if len(toks) != 3 and len(toks) != 4:
        print("ERR SYNTAX")
        return False
    limit = parse_int(toks[2])
    if not in_range(limit, 1, 1000):
        print("ERR ARG")
        return False
    kind = None
    if len(toks) == 4:
        kind = toks[3]
        if not valid_kind(kind):
            print("ERR ARG")
            return False
    rows = ordered(state, kind)
    shown = rows[:limit]
    print("OK RANK %d" % len(shown))
    position = 1
    for shape in shown:
        print("RANK %d %s %d" % (position, shape["id"], shape["area"]))
        position += 1
    return True
