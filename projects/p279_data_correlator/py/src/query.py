"""Predicate scans and listing queries over the dataset store."""

from parser import ERR_ARG, ERR_NO_DS, ERR_SYNTAX, parse_coord


def window_scan(item, lo, hi):
    count = 0
    total = 0
    hits = []
    for i in range(item.size()):
        x = item.xs[i]
        if x < lo or x > hi:
            continue
        count += 1
        total += item.ys[i]
        hits.append(i + 1)
    return count, total, hits


def handle_range(store, toks):
    if len(toks) != 4:
        return ERR_SYNTAX
    item = store.get(toks[1])
    if item is None:
        return ERR_NO_DS
    lo = parse_coord(toks[2])
    hi = parse_coord(toks[3])
    if lo is None or hi is None:
        return ERR_ARG
    count, total, hits = window_scan(item, lo, hi)
    if hits:
        tag = ",".join(str(v) for v in hits)
    else:
        tag = "-"
    return "OK count=%d sy=%d idx=%s" % (count, total, tag)


def handle_list(store, toks):
    if len(toks) != 1:
        return ERR_SYNTAX
    ids = store.sorted_ids()
    parts = []
    for ds_id in ids:
        item = store.data[ds_id]
        parts.append("%s:%s:%d" % (ds_id, item.name, item.size()))
    if not parts:
        return "OK c=0 -"
    return "OK c=%d %s" % (len(parts), " ".join(parts))
