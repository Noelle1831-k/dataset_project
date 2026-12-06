"""State-changing commands and their invariant checks."""

from parser import in_range, parse_int, valid_id, valid_kind, valid_op
import history
import store


def fail(code):
    """Emit a stable protocol error without terminating the session."""
    print("ERR " + code)
    return False


def inside_canvas(state, shape):
    """Return True when a candidate bounding box is fully on-canvas."""
    if shape["x"] < 0 or shape["y"] < 0:
        return False
    if shape["x"] + shape["w"] > state["cw"]:
        return False
    if shape["y"] + shape["h"] > state["ch"]:
        return False
    return True


def cmd_canvas(state, toks):
    """Create a fresh canvas and discard every prior entity and snapshot."""
    if len(toks) != 3:
        return fail("SYNTAX")
    width = parse_int(toks[1])
    height = parse_int(toks[2])
    if not in_range(width, 1, 100000) or not in_range(height, 1, 100000):
        return fail("ARG")
    state["cw"] = width
    state["ch"] = height
    state["shapes"] = []
    state["history"] = []
    print("OK CANVAS %d %d" % (width, height))
    return True


def cmd_def(state, toks):
    """Define a shape after validation, duplicate, capacity, and bounds checks."""
    if len(toks) != 7:
        return fail("SYNTAX")
    shape_id = toks[1]
    kind = toks[2]
    if not valid_id(shape_id) or not valid_kind(kind):
        return fail("ARG")
    x = parse_int(toks[3])
    y = parse_int(toks[4])
    w = parse_int(toks[5])
    h = parse_int(toks[6])
    if not in_range(x, 0, 100000) or not in_range(y, 0, 100000):
        return fail("ARG")
    if not in_range(w, 1, 100000) or not in_range(h, 1, 100000):
        return fail("ARG")
    if store.find_index(state, shape_id) >= 0:
        return fail("DUP")
    candidate = {
        "id": shape_id,
        "kind": kind,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "rot": 0,
        "skew": 0,
        "area": 0,
    }
    if not inside_canvas(state, candidate):
        return fail("BOUNDS")
    store.refresh_area(candidate)
    if not store.add_shape(state, candidate):
        return fail("FULL")
    history.record(state, "DEF", candidate)
    print("OK DEF " + shape_id)
    return True


def cmd_apply(state, toks):
    """Apply one of four integer transformations to a live shape."""
    if len(toks) < 4:
        return fail("SYNTAX")
    shape_id = toks[1]
    op = toks[2]
    if not valid_id(shape_id) or not valid_op(op):
        return fail("ARG")
    expected = 5 if op == "MOVE" else 4
    if len(toks) != expected:
        return fail("SYNTAX")
    index = store.find_index(state, shape_id)
    if index < 0:
        return fail("NOENT")
    old = store.copy_shape(state["shapes"][index])
    candidate = store.copy_shape(old)
    if op == "MOVE":
        dx = parse_int(toks[3])
        dy = parse_int(toks[4])
        if not in_range(dx, -100000, 100000) or not in_range(dy, -100000, 100000):
            return fail("ARG")
        candidate["x"] = old["x"] + dx
        candidate["y"] = old["y"] + dy
    elif op == "SCALE":
        pct = parse_int(toks[3])
        if not in_range(pct, 1, 400):
            return fail("ARG")
        candidate["w"] = max(1, (old["w"] * pct) // 100)
        candidate["h"] = max(1, (old["h"] * pct) // 100)
    elif op == "ROTATE":
        deg = parse_int(toks[3])
        if deg not in (0, 90, 180, 270):
            return fail("ARG")
        if deg == 90 or deg == 270:
            candidate["w"] = old["h"]
            candidate["h"] = old["w"]
        candidate["rot"] = (old["rot"] + deg) % 360
    else:
        delta = parse_int(toks[3])
        if not in_range(delta, -50, 50):
            return fail("ARG")
        new_skew = old["skew"] + delta
        if new_skew < -100 or new_skew > 100:
            return fail("ARG")
        candidate["skew"] = new_skew
        candidate["w"] = old["w"] + (abs(delta) * old["h"]) // 100
    if not inside_canvas(state, candidate):
        return fail("BOUNDS")
    store.refresh_area(candidate)
    history.record(state, "APPLY", old)
    state["shapes"][index] = candidate
    print("OK APPLY %s %s" % (shape_id, op))
    return True


def cmd_delete(state, toks):
    """Delete a shape, retaining its prior body for inverse replay."""
    if len(toks) != 2:
        return fail("SYNTAX")
    shape_id = toks[1]
    if not valid_id(shape_id):
        return fail("ARG")
    index = store.find_index(state, shape_id)
    if index < 0:
        return fail("NOENT")
    old = store.remove_at(state, index)
    history.record(state, "DELETE", old)
    print("OK DELETE " + shape_id)
    return True
