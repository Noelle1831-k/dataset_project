"""Aggregate statistics, integer division and shared delta helpers."""

from parser import INT_MIN, INT_MAX
from store import get_set


def abs_int(x):
    return -x if x < 0 else x


def trunc_div(num, den):
    if den == 0:
        return 0
    if num < 0:
        return -((-num) // den)
    return num // den


def row_overlap(a, b):
    common = []
    for rid in a.rows:
        if rid in b.rows:
            common.append(rid)
    common.sort()
    miss_a = 0
    for rid in a.rows:
        if rid not in b.rows:
            miss_a += 1
    miss_b = 0
    for rid in b.rows:
        if rid not in a.rows:
            miss_b += 1
    return common, miss_a, miss_b


def col_delta(a, b, col, ids):
    diffs = 0
    delta = 0
    peak = 0
    for rid in ids:
        raw = a.rows[rid][col - 1] - b.rows[rid][col - 1]
        dist = abs_int(raw)
        if dist == 0:
            continue
        diffs += 1
        delta += dist
        if dist > peak:
            peak = dist
    return diffs, delta, peak


def stats_of(ds):
    rows = len(ds.rows)
    cells = rows * ds.cols
    total = 0
    low = 0
    high = 0
    seen = set()
    first = True
    for rid in ds.rows:
        for val in ds.rows[rid]:
            if first:
                low = val
                high = val
                first = False
            elif val < low:
                low = val
            elif val > high:
                high = val
            total += val
            seen.add(val)
    return {
        "rows": rows, "cols": ds.cols, "cells": cells, "sum": total,
        "mean": trunc_div(total, cells), "min": low, "max": high,
        "distinct": len(seen),
    }


def cmd_stats(store, args):
    if len(args) != 1:
        return "ARGS", None
    ds = get_set(store, args[0])
    if ds is None:
        return "NOENT", None
    return None, stats_of(ds)
