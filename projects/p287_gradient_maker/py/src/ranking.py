"""Deterministic multi-key ranking: metric descending, then id ascending."""

import parser
import query

TOP_LIMIT = 64


def metric_value(g, metric):
    if metric == "stops":
        return g.count()
    if metric == "span":
        return g.span()
    if metric == "alpha":
        return g.opacity
    return g.mean_lum()


def rank_rows(store, flt, metric):
    rows = []
    for gid in query.candidates(store, flt):
        rows.append((metric_value(store.get(gid), metric), gid))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    return rows


def handle_top(store, args):
    if len(args) < 2 or len(args) > 3:
        return ["ERR ARG"]
    k = parser.as_int(args[0])
    if not parser.in_range(k, 1, TOP_LIMIT):
        return ["ERR RANGE"]
    metric = parser.pick(args[1], parser.METRICS)
    if metric is None:
        return ["ERR METRIC"]
    flt = "all"
    if len(args) == 3:
        flt = parser.pick(args[2], parser.FILTERS)
        if flt is None:
            return ["ERR FILTER"]
    rows = rank_rows(store, flt, metric)
    kept = rows[:k]
    lines = ["TOP %d" % len(kept)]
    for i in range(len(kept)):
        lines.append("%d %s %d" % (i + 1, kept[i][1], kept[i][0]))
    return lines
