"""Filtering, listing and predicate matching over the shape store."""

import parser
import store


def matches(shape, group):
    if group == 0:
        return True
    return shape["group"] == group


def select(state, group):
    """Collect shapes that belong to the requested group (0 means all)."""
    items = []
    for shape in store.all_shapes(state):
        if matches(shape, group):
            items.append(shape)
    return items


def format_row(shape):
    return "%d %s %d %d %d %d %d %d %d" % (
        shape["id"],
        shape["type"],
        shape["x"],
        shape["y"],
        shape["w"],
        shape["h"],
        shape["color"],
        shape["group"],
        store.shape_area(shape),
    )


def parse_group(tokens):
    """Return (group, error). Group 0 means every shape."""
    if len(tokens) == 0:
        return 0, None
    if len(tokens) > 1:
        return 0, "SYNTAX"
    gid = parser.parse_int(tokens[0])
    if gid is None:
        return 0, "SYNTAX"
    if gid < 0 or gid > parser.MAX_ID:
        return 0, "RANGE"
    return gid, None


def cmd_list(state, tokens):
    group, error = parse_group(tokens)
    if error is not None:
        return "ERR " + error
    items = select(state, group)
    lines = ["LIST %d" % len(items)]
    for shape in items:
        lines.append(format_row(shape))
    return "\n".join(lines)
