"""Deterministic multi-key ranking of symptom records."""


def rank_key(rec):
    """Ascending key whose first components are negated numeric priorities."""
    return (-rec["severity"], -rec["duration"], rec["day"], rec["id"])


def rank_all(store, sym):
    """Return every matching record ordered by the full rank key."""
    rows = store.matching(sym)
    rows.sort(key=rank_key)
    return rows


def top_k(rows, limit):
    """Take a bounded prefix without slicing beyond the available rows."""
    target = limit if limit < len(rows) else len(rows)
    selected = []
    index = 0
    while index < target:
        selected.append(rows[index])
        index += 1
    return selected


def rank_records(store, limit, sym):
    return top_k(rank_all(store, sym), limit)


