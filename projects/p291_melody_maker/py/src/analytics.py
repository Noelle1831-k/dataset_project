"""Aggregate integer statistics over the live melody."""

try:
    from . import ranking
except ImportError:
    import ranking


def median_of(values):
    """Lower-middle integer median for even counts (floor of the two middles)."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def stats(store):
    """Return the formatted STATS line; empty melody uses lo/hi = -1."""
    events = store.events
    total = 0
    hits = 0
    lo = -1
    hi = -1
    pitches = []
    durs = []
    for ev in events:
        total += ev.dur
        durs.append(ev.dur)
        if ev.pitch not in pitches:
            pitches.append(ev.pitch)
        if lo < 0 or ev.pitch < lo:
            lo = ev.pitch
        if ev.pitch > hi:
            hi = ev.pitch
        if ranking.in_scale(store, ev.pitch):
            hits += 1
    count = len(events)
    mean = 0
    if count > 0:
        mean = total // count
    med = median_of(durs)
    return "STATS cnt=%d total=%d mean=%d med=%d lo=%d hi=%d dist=%d hits=%d" % (
        count,
        total,
        mean,
        med,
        lo,
        hi,
        len(pitches),
        hits,
    )
