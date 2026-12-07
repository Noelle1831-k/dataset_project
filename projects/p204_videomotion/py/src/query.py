"""Timeline range scans and deterministic overlap filtering."""


def overlaps(event, low, high):
    """Half-open interval overlap predicate: [start,end) with [low,high)."""
    return event.start < high and event.end > low


def query_range(store, low, high):
    """Filter events by overlap and order them by start, end, then id."""
    selected = []
    for event in store.all_events():
        if overlaps(event, low, high):
            selected.append(event)
    selected.sort(key=lambda item: (item.start, item.end, item.ident))
    return selected


def covering_span(events):
    """Return the union length of all supplied half-open intervals."""
    if not events:
        return 0
    ordered = sorted(events, key=lambda item: (item.start, item.end, item.ident))
    total = 0
    left = ordered[0].start
    right = ordered[0].end
    index = 1
    while index < len(ordered):
        item = ordered[index]
        if item.start <= right:
            if item.end > right:
                right = item.end
        else:
            total += right - left
            left = item.start
            right = item.end
        index += 1
    total += right - left
    return total
