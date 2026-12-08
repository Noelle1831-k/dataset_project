"""Predicate filtering, coordinate lookup, and ranked color queries."""

from lexer import ParseError
from registry import Registry


def filter_color(state, color):
    """Build a color filter record with exact basis-point occupancy."""
    if color < 1 or color > state.colors:
        raise ParseError("ERR BOUNDS")
    reg = Registry(state)
    count = reg.count_color(color)
    return (
        "FILTER color={} count={} pct={} cleared={}".format(
            color, count, reg.basis_points(count), reg.cleared_count(color)
        )
    )


def lookup_cell(state, x, y):
    """Return one board cell after checked rectangular bounds."""
    if x < 0 or x >= state.width or y < 0 or y >= state.height:
        raise ParseError("ERR BOUNDS")
    return "CELL x={} y={} color={}".format(x, y, state.board[y][x])


def rank_colors(state, limit):
    """Sort colors by clears descending then color id ascending."""
    if limit < 1 or limit > state.colors:
        raise ParseError("ERR BOUNDS")
    ordered = sorted(
        range(1, state.colors + 1),
        key=lambda color: (-state.cleared.get(color, 0), color),
    )
    lines = ["RANK k={}".format(limit)]
    for position, color in enumerate(ordered[:limit], start=1):
        lines.append(
            "RANKROW pos={} color={} cleared={}".format(
                position, color, state.cleared.get(color, 0)
            )
        )
    return lines
