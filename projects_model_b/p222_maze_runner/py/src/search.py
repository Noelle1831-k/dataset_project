"""Predicate filtering, multi-key ordering and top-K cell queries."""

from domain import KINDS, OPEN, SORTS, STAR, WALL, manhattan
from lexer import parse_choice, parse_int, reject_unknown_keys
from ops import failure, success

DEFAULT_LIMIT = 200
MAX_LIMIT = 1000


def _matches(reg, kind, row, col):
    """Predicate dispatch for the three supported query kinds."""
    cell = reg.grid[row][col]
    if kind == STAR:
        return cell == STAR and reg.has_star(row, col)
    if kind == WALL:
        return cell == WALL
    return cell == OPEN


def _order_key(mode, origin, row, col, distance):
    """Stable primary/secondary sort keys, always integers."""
    if mode == "row":
        return (row, col)
    if mode == "col":
        return (col, row)
    return (distance, row, col)


def run_query(reg, kv):
    """Filter board cells, order them deterministically and emit top-K rows."""
    if not reg.ready:
        return failure("NO_INIT")
    if reject_unknown_keys(kv, ("kind", "sort", "limit")):
        return failure("BAD_ARG")
    kind = parse_choice(kv.get("kind"), KINDS)
    if kind is None:
        return failure("BAD_ARG")
    mode = "dist"
    if "sort" in kv:
        mode = parse_choice(kv["sort"], SORTS)
        if mode is None:
            return failure("BAD_ARG")
    limit = DEFAULT_LIMIT
    if "limit" in kv:
        limit = parse_int(kv["limit"], 0, MAX_LIMIT)
        if limit is None:
            return failure("BAD_ARG")
    cells = []
    for row in range(reg.rows):
        for col in range(reg.cols):
            if _matches(reg, kind, row, col):
                dist = manhattan((reg.row, reg.col), (row, col))
                cells.append((_order_key(mode, (reg.row, reg.col), row, col, dist),
                              row, col, dist))
    cells.sort()
    shown = cells[:limit]
    lines = [
        "CELL r={} c={} kind={} dist={}".format(row, col, kind, dist)
        for _, row, col, dist in shown
    ]
    lines.append("OK QUERY count={}".format(len(shown)))
    return success(lines)
