"""Deterministic top-K ranking for motion intensity scores."""


def rank_key(event):
    """Higher score first, then earlier start, then smaller identifier."""
    return (-event.score, event.start, event.end, event.ident)


def top_events(store, limit):
    """Return at most limit events under the stable multi-key ordering."""
    ordered = sorted(store.all_events(), key=rank_key)
    selected = []
    index = 0
    while index < len(ordered) and index < limit:
        selected.append(ordered[index])
        index += 1
    return selected


def rank_position(store, ident):
    """Return the one-based rank of an event, or zero when it is absent."""
    ordered = top_events(store, store.count())
    for index, event in enumerate(ordered):
        if event.ident == ident:
            return index + 1
    return 0
