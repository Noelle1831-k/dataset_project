"""Deterministic area ranking with explicit tie breaking."""

from parser import parse_int, require_count
from store import shape_area


def ranked_shapes(shapes, count):
    """Sort by descending area, then ascending id, and take a prefix."""
    ordered = sorted(shapes, key=lambda item: (-shape_area(item), item["id"]))
    return ordered[:count]


def top_command(state, args):
    """TOP n prints a count header and positional rank rows."""
    if not require_count(args, 1):
        return ["ERR SYNTAX"]
    try:
        requested = parse_int(args[0])
    except ValueError:
        return ["ERR SYNTAX"]
    if requested < 0:
        return ["ERR DOMAIN"]
    selected = ranked_shapes(state["shapes"], requested)
    lines = ["COUNT " + str(len(selected))]
    position = 0
    for shape in selected:
        position += 1
        lines.append("RANK {} {} {}".format(position, shape["id"], shape_area(shape)))
    return lines
