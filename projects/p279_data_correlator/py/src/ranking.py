"""Deterministic top-K ranking by absolute Pearson strength."""

from parser import ERR_ARG, ERR_SYNTAX, parse_positive
from store import MAX_DATASETS
import analytics


def collect(store):
    rows = []
    for ds_id in store.sorted_ids():
        item = store.get(ds_id)
        if item is None or item.size() < 2:
            continue
        value = analytics.pearson_bps(item)
        if value is None:
            continue
        rows.append((ds_id, value))
    return rows


def rank_rows(rows, limit):
    ordered = sorted(rows, key=lambda row: (-abs(row[1]), row[0]))
    result = []
    for i in range(len(ordered)):
        if i >= limit:
            break
        result.append(ordered[i])
    return result


def handle_top(store, toks):
    if len(toks) != 2:
        return ERR_SYNTAX
    limit = parse_positive(toks[1], 1, MAX_DATASETS)
    if limit is None:
        return ERR_ARG
    picked = rank_rows(collect(store), limit)
    if not picked:
        return "OK c=0 -"
    parts = []
    for ds_id, value in picked:
        parts.append("%s:%d" % (ds_id, value))
    return "OK c=%d %s" % (len(picked), " ".join(parts))
