"""Deterministic multi-key ranking and top-K selection."""


def rank_key(rule):
    return (-rule.risk(), rule.rid)


def sort_by_risk(store):
    rows = store.ordered()
    rows.sort(key=rank_key)
    return rows


def top_rules(store, k):
    if k is None:
        return "ERR BAD_K"
    if k <= 0:
        return "ERR BAD_K"
    ranked = sort_by_risk(store)
    if k > len(ranked):
        picked = ranked
    else:
        picked = ranked[:k]
    parts = ["TOP", str(len(picked))]
    for rule in picked:
        parts.append("%d:%s:%d" % (rule.rid, rule.name, rule.risk()))
    return " ".join(parts)


def position_of(store, rid):
    ranked = sort_by_risk(store)
    index = 0
    while index < len(ranked):
        if ranked[index].rid == rid:
            return index + 1
        index += 1
    return 0
