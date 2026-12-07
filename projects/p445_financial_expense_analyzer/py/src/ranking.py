"""Deterministic multi-key ranking: amount descending, then id ascending."""


def amount_key(exp):
    return (-exp.amount, exp.eid)


def by_amount_then_id(items):
    """Stable deterministic order used by LIST and TOP."""
    return sorted(items, key=amount_key)


def rank_amounts(values):
    """Ascending numeric order for the analytics median scan."""
    copy = list(values)
    copy.sort()
    return copy


def descending_index(items, limit):
    """Yield at most `limit` records from the ranked stream."""
    ordered = by_amount_then_id(items)
    index = 0
    while index < len(ordered) and index < limit:
        yield ordered[index]
        index += 1


def best_of(items):
    """Highest amount with the smallest id as tie-break, or None."""
    chosen = None
    for exp in items:
        if chosen is None:
            chosen = exp
        elif exp.amount > chosen.amount:
            chosen = exp
        elif exp.amount == chosen.amount and exp.eid < chosen.eid:
            chosen = exp
    return chosen
