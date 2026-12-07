"""Deterministic multi-key ranking of discrepancy rows."""

from parser import parse_int
from store import get_set
from analytics import abs_int, row_overlap


def rank_by_delta(a, b, col, limit):
    common, miss_a, miss_b = row_overlap(a, b)
    items = []
    for rid in common:
        va = a.rows[rid][col - 1]
        vb = b.rows[rid][col - 1]
        dist = abs_int(va - vb)
        items.append({"row": rid, "d": dist, "a": va, "b": vb})
    items.sort(key=lambda it: (-it["d"], it["row"]))
    picked = items[:limit]
    return {"col": col, "k": limit, "n": len(picked), "rows": picked,
            "miss_a": miss_a, "miss_b": miss_b}


def cmd_rank(store, args):
    if len(args) != 4:
        return "ARGS", None
    a = get_set(store, args[0])
    if a is None:
        return "NOENT", None
    b = get_set(store, args[1])
    if b is None:
        return "NOENT", None
    if a.cols != b.cols:
        return "COLS", None
    col = parse_int(args[2])
    if col is None:
        return "ARGS", None
    if col < 1 or col > a.cols:
        return "RANGE", None
    k = parse_int(args[3])
    if k is None:
        return "ARGS", None
    if k < 1 or k > 50:
        return "RANGE", None
    return None, rank_by_delta(a, b, col, k)
