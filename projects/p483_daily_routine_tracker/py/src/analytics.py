"""Aggregate integer statistics over the routine collection."""


def aggregate(store):
    """Return (count, total_min, mean, ok, skip, best_streak, best_id)."""
    records = store.sorted_by_id()
    count = len(records)
    if count == 0:
        return (0, 0, 0, 0, 0, 0, "-")
    total_min = 0
    completions = 0
    skips = 0
    best_streak = -1
    best_id = "-"
    for item in records:
        total_min += item.duration
        completions += item.ok
        skips += item.skip
        if item.streak > best_streak:
            best_streak = item.streak
            best_id = item.rid
        elif item.streak == best_streak and item.rid < best_id:
            best_id = item.rid
    mean = total_min // count
    return (count, total_min, mean, completions, skips, best_streak, best_id)


def stats(store):
    count, total_min, mean, completions, skips, best_streak, best_id = aggregate(store)
    return "STATS %d %d %d %d %d %d %s" % (
        count,
        total_min,
        mean,
        completions,
        skips,
        best_streak,
        best_id,
    )
