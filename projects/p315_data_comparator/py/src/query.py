"""Column scans, discrepancy listing and cross-set comparison."""

from parser import parse_int
from store import get_set, row_ids
from analytics import abs_int, col_delta, row_overlap


def compare_sets(a, b):
    common, miss_a, miss_b = row_overlap(a, b)
    cols = []
    total_diffs = 0
    total_delta = 0
    for col in range(1, a.cols + 1):
        diffs, delta, peak = col_delta(a, b, col, common)
        if diffs > 0:
            cols.append({"col": col, "diffs": diffs, "delta": delta, "max": peak})
        total_diffs += diffs
        total_delta += delta
    return {
        "common": len(common), "miss_a": miss_a, "miss_b": miss_b,
        "cols": a.cols, "diffs": total_diffs, "delta": total_delta,
        "detail": cols,
    }


def column_diffs(a, b, col):
    common, miss_a, miss_b = row_overlap(a, b)
    rows = []
    delta = 0
    for rid in common:
        va = a.rows[rid][col - 1]
        vb = b.rows[rid][col - 1]
        dist = abs_int(va - vb)
        if dist == 0:
            continue
        rows.append({"row": rid, "d": dist, "a": va, "b": vb})
        delta += dist
    return {"col": col, "rows": rows, "delta": delta,
            "miss_a": miss_a, "miss_b": miss_b}


def resolve_pair(store, args, need_col):
    if len(args) != (3 if need_col else 2):
        return "ARGS", None, None
    a = get_set(store, args[0])
    if a is None:
        return "NOENT", None, None
    b = get_set(store, args[1])
    if b is None:
        return "NOENT", None, None
    if a.cols != b.cols:
        return "COLS", None, None
    return None, a, b


def cmd_compare(store, args):
    err, a, b = resolve_pair(store, args, False)
    if err is not None:
        return err, None
    return None, compare_sets(a, b)


def cmd_diffs(store, args):
    err, a, b = resolve_pair(store, args, True)
    if err is not None:
        return err, None
    col = parse_int(args[2])
    if col is None:
        return "ARGS", None
    if col < 1 or col > a.cols:
        return "RANGE", None
    return None, column_diffs(a, b, col)


def cmd_dump(store, args):
    if len(args) != 1:
        return "ARGS", None
    ds = get_set(store, args[0])
    if ds is None:
        return "NOENT", None
    rows = []
    for rid in row_ids(ds):
        rows.append({"row": rid, "v": list(ds.rows[rid])})
    return None, {"name": ds.name, "cols": ds.cols, "rows": rows}
