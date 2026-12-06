"""Filtering, lookup, and intersection scans over live shapes."""

from parser import in_range, parse_int, valid_id, valid_kind
import store


def by_id(state):
    """Return shapes in canonical ascending-id order."""
    return sorted(state["shapes"], key=lambda shape: shape["id"])


def print_shape(shape):
    """Render the single canonical shape record."""
    print("SHAPE %s %s %d %d %d %d %d %d %d" % (
        shape["id"], shape["kind"], shape["x"], shape["y"],
        shape["w"], shape["h"], shape["rot"], shape["skew"],
        shape["area"],
    ))


def cmd_list(state, toks):
    """List either all shapes or a single kind filter."""
    if len(toks) != 2 and len(toks) != 3:
        print("ERR SYNTAX")
        return False
    kind = None
    if len(toks) == 3:
        kind = toks[2]
        if not valid_kind(kind):
            print("ERR ARG")
            return False
    rows = by_id(state)
    if kind is not None:
        rows = [shape for shape in rows if shape["kind"] == kind]
    print("OK LIST %d" % len(rows))
    for shape in rows:
        print_shape(shape)
    return True


def cmd_find(state, toks):
    """Fetch one shape by id."""
    if len(toks) != 3:
        print("ERR SYNTAX")
        return False
    shape_id = toks[2]
    if not valid_id(shape_id):
        print("ERR ARG")
        return False
    index = store.find_index(state, shape_id)
    if index < 0:
        print("ERR NOENT")
        return False
    print("OK FIND 1")
    print_shape(state["shapes"][index])
    return True


def cmd_intersect(state, toks):
    """Scan shapes whose inclusive bounding boxes meet the query rectangle."""
    if len(toks) != 6 and len(toks) != 7:
        print("ERR SYNTAX")
        return False
    x1 = parse_int(toks[2])
    y1 = parse_int(toks[3])
    x2 = parse_int(toks[4])
    y2 = parse_int(toks[5])
    if not in_range(x1, 0, 100000) or not in_range(y1, 0, 100000):
        print("ERR ARG")
        return False
    if not in_range(x2, 0, 100000) or not in_range(y2, 0, 100000):
        print("ERR ARG")
        return False
    if x1 > x2 or y1 > y2:
        print("ERR ARG")
        return False
    kind = None
    if len(toks) == 7:
        kind = toks[6]
        if not valid_kind(kind):
            print("ERR ARG")
            return False
    rows = []
    for shape in by_id(state):
        if kind is not None and shape["kind"] != kind:
            continue
        if shape["x"] <= x2 and shape["x"] + shape["w"] >= x1:
            if shape["y"] <= y2 and shape["y"] + shape["h"] >= y1:
                rows.append(shape)
    print("OK INTERSECT %d" % len(rows))
    for shape in rows:
        print_shape(shape)
    return True


def dispatch_query(state, toks):
    """Route the three query subcommands."""
    if len(toks) < 2:
        print("ERR SYNTAX")
        return False
    sub = toks[1]
    if sub == "LIST":
        return cmd_list(state, toks)
    if sub == "FIND":
        return cmd_find(state, toks)
    if sub == "INTERSECT":
        return cmd_intersect(state, toks)
    print("ERR SYNTAX")
    return False
