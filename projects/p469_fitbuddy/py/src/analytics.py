"""Aggregate statistics and integer median/report formatting."""

from parser import arity


def median_minutes(store):
    """Exact integer median; even sizes average the two middle values."""
    values = []
    for exid in store.sorted_ids():
        values.append(store.exercises[exid].minutes)
    values.sort()
    if not values:
        return 0
    mid = len(values) // 2
    if len(values) % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def top_muscle(store):
    """Most frequent muscle group, lexicographic tie-break on the name."""
    counts = {}
    for exid in store.sorted_ids():
        muscle = store.exercises[exid].muscle
        counts[muscle] = counts.get(muscle, 0) + 1
    best = None
    best_count = 0
    for name in sorted(counts.keys()):
        if counts[name] > best_count:
            best = name
            best_count = counts[name]
    return best


def log_totals(store):
    """Sum kcal and distinct days, skipping rows for deleted exercises."""
    total_kcal = 0
    days = set()
    i = 0
    while i < len(store.logs):
        log = store.logs[i]
        ex = store.get(log.exid)
        if ex is not None:
            total_kcal += log.kcal
            days.add(log.day)
        i += 1
    return (total_kcal, len(days))


def stats_command(store, tokens):
    """STATS -> fixed seven-line report with a top_muscle summary."""
    if not arity(tokens, 1):
        return ["ERR ARG"]
    ids = store.sorted_ids()
    count = len(ids)
    total_minutes = 0
    total_intensity = 0
    for exid in ids:
        total_minutes += store.exercises[exid].minutes
        total_intensity += store.exercises[exid].intensity
    avg_intensity = 0
    if count > 0:
        avg_intensity = total_intensity // count
    total_kcal, day_count = log_totals(store)
    top = top_muscle(store)
    if top is None:
        top = "-"
    return [
        "STATS",
        "exercises " + str(count),
        "capacity_minutes " + str(total_minutes),
        "avg_intensity " + str(avg_intensity),
        "logged_kcal " + str(total_kcal),
        "logged_days " + str(day_count),
        "median_minutes " + str(median_minutes(store)),
        "top_muscle " + top,
    ]

