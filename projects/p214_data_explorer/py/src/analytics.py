"""Aggregations: column statistics and grouped rollups with exact integers."""

from parser import ERR_ARITY, ERR_BAD_AGG, ERR_NO_COL, ERR_NO_TABLE, ERR_SYNTAX
from parser import fail

AGGS = ("sum", "avg", "min", "max", "count")


def trunc_div(total, count):
    """Truncate toward zero: Python's // floors, so handle the sign explicitly."""
    if count == 0:
        return 0
    magnitude = abs(total) // count
    if total < 0:
        return -magnitude
    return magnitude


def column_stats(table, idx):
    count = 0
    total = 0
    low = 0
    high = 0
    for rid in table.row_ids():
        value = table.rows[rid][idx]
        if count == 0:
            low = value
            high = value
        elif value < low:
            low = value
        elif value > high:
            high = value
        count += 1
        total += value
    mean = trunc_div(total, count)
    return count, total, low, high, mean


def handle_stats(store, hist, args):
    if len(args) != 2:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    idx = table.col_index(args[1])
    if idx < 0:
        fail(ERR_NO_COL)
        return
    count, total, low, high, mean = column_stats(table, idx)
    parts = ["STATS", str(count), str(total), str(low), str(high), str(mean)]
    print(" ".join(parts))


def select_agg(bucket, agg):
    if agg == "sum":
        return bucket["sum"]
    if agg == "avg":
        return trunc_div(bucket["sum"], bucket["count"])
    if agg == "min":
        return bucket["min"]
    if agg == "max":
        return bucket["max"]
    return bucket["count"]


def group_rows(table, gidx, vidx, agg):
    buckets = {}
    for rid in table.row_ids():
        key = table.rows[rid][gidx]
        value = table.rows[rid][vidx]
        if key not in buckets:
            buckets[key] = {"count": 0, "sum": 0, "min": value, "max": value}
        bucket = buckets[key]
        bucket["count"] += 1
        bucket["sum"] += value
        if value < bucket["min"]:
            bucket["min"] = value
        if value > bucket["max"]:
            bucket["max"] = value
    result = []
    for key in sorted(buckets.keys()):
        result.append((key, select_agg(buckets[key], agg)))
    return result


def handle_group(store, hist, args):
    if len(args) != 4:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    gidx = table.col_index(args[1])
    if gidx < 0:
        fail(ERR_NO_COL)
        return
    vidx = table.col_index(args[2])
    if vidx < 0:
        fail(ERR_NO_COL)
        return
    agg = args[3]
    if agg not in AGGS:
        fail(ERR_BAD_AGG)
        return
    rows = group_rows(table, gidx, vidx, agg)
    count = 0
    for key, value in rows:
        print("GROUP " + str(key) + " " + str(value))
        count += 1
    print("END " + str(count))
