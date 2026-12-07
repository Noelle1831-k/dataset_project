"""Deterministic multi-key ranking with stable tie-breaking."""

MAX_TOP = 1000000


def _order(item):
    return (-item.risk, -item.sev, item.iid)


def ranked_items(store):
    ranked = []
    for item in store.items:
        ranked.append(item)
    ranked.sort(key=_order)
    return ranked


def cmd_top(store, k):
    ranked = ranked_items(store)
    limit = min(k, len(ranked))
    lines = ["OK %d" % limit]
    for pos in range(limit):
        item = ranked[pos]
        lines.append("RANK %d %d %d %d" % (pos + 1, item.iid, item.sev, item.risk))
    return lines


def rank_position(store, iid):
    ranked = ranked_items(store)
    for pos in range(len(ranked)):
        if ranked[pos].iid == iid:
            return pos + 1
    return -1
