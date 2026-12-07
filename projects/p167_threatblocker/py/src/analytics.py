"""Integer-only aggregate statistics and report formatting."""


def mean_hits(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_hits(values):
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def enabled_rate_bp(enabled, count):
    if count <= 0:
        return 0
    return enabled * 10000 // count


def collect(store):
    rows = store.ordered()
    values = []
    total = 0
    maxsev = 0
    enabled = 0
    for rule in rows:
        values.append(rule.hits)
        total += rule.hits
        if rule.sev > maxsev:
            maxsev = rule.sev
        if rule.en:
            enabled += 1
    return rows, values, total, maxsev, enabled


def stats(store):
    rows, values, total, maxsev, enabled = collect(store)
    count = len(rows)
    if count == 0:
        return "STATS 0 0 0 0 0 0"
    mean = total // count
    median = median_hits(values)
    rate = enabled_rate_bp(enabled, count)
    return "STATS %d %d %d %d %d %d" % (count, total, mean, median, maxsev, rate)
