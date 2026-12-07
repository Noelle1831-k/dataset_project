"""Aggregate reporting and calendar window sweeps."""

from parser import parse_int, KINDS


def median_of(values):
    """Lower median of an already sorted list, zero for an empty list."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def busiest_kind(kind_counts):
    """Most approved kind, ties resolved by ascending name."""
    best = "NONE"
    best_hits = 0
    for name in KINDS:
        hits = kind_counts.get(name, 0)
        if hits > best_hits:
            best = name
            best_hits = hits
    return best


def cmd_stats(store, tokens):
    """STATS -> global counters, integer averages and approved-day profile."""
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    pending = 0
    approved = 0
    rejected = 0
    used = 0
    urgent = 0
    days = []
    kind_counts = {}
    names = set()
    for row in store.requests:
        names.add(row.emp)
        if row.status == "PENDING":
            pending += 1
            if row.priority >= 7:
                urgent += 1
        elif row.status == "APPROVED":
            approved += 1
            used += row.days
            days.append(row.days)
            kind_counts[row.kind] = kind_counts.get(row.kind, 0) + 1
        else:
            rejected += 1
    days.sort()
    if approved > 0:
        avg = used // approved
        median = median_of(days)
    else:
        avg = 0
        median = 0
    return ["STATS %d %d %d %d %d %d %d %s %d %d" % (
        len(store.requests), pending, approved, rejected, used,
        avg, median, busiest_kind(kind_counts), len(names), urgent)]


def cmd_window(store, tokens):
    """WINDOW a b -> overlapping approvals, covered days and peak headcount."""
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    lo = parse_int(tokens[1], 1, 365)
    hi = parse_int(tokens[2], 1, 365)
    if lo is None or hi is None or lo > hi:
        return ["ERR ARG"]
    buckets = [0] * 367
    hits = 0
    covered = 0
    for row in store.requests:
        if row.status != "APPROVED":
            continue
        first = row.start
        last = row.end_day()
        if first > hi or last < lo:
            continue
        if first < lo:
            first = lo
        if last > hi:
            last = hi
        hits += 1
        covered += last - first + 1
        for day in range(first, last + 1):
            buckets[day] += 1
    peak = 0
    for day in range(lo, hi + 1):
        if buckets[day] > peak:
            peak = buckets[day]
    return ["WINDOW %d %d %d %d %d" % (lo, hi, hits, covered, peak)]
