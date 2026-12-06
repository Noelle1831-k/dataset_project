"""Aggregate statistics, median/mean helpers and report formatting."""


def median_of_sorted(values):
    count = len(values)
    if count == 0:
        return 0
    mid = count // 2
    if count % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def mean_of(values):
    if not values:
        return 0
    return sum(values) // len(values)


def aggregate_line(values):
    ordered = sorted(values)
    if not ordered:
        return "AGG count=0 sum=0 min=0 max=0 mean=0 median=0"
    total = sum(ordered)
    return "AGG count=%d sum=%d min=%d max=%d mean=%d median=%d" % (
        len(ordered), total, ordered[0], ordered[-1],
        total // len(ordered), median_of_sorted(ordered))


def stats(store):
    lines = []
    tally = store.kind_counts()
    for kind in sorted(tally.keys()):
        if tally[kind] > 0:
            lines.append("KIND %s %d" % (kind, tally[kind]))
    bodies = store.sorted_bodies()
    total_radius = 0
    for body in bodies:
        total_radius += body.radius
    distances = [body.distance for body in bodies]
    deepest = "-"
    best = -1
    for body in bodies:
        depth = store.depth(body.bid)
        if depth > best:
            best = depth
            deepest = body.bid
    lines.append("TOTAL bodies=%d radius=%d distance_mean=%d distance_median=%d deepest=%s" % (
        len(bodies), total_radius, mean_of(distances),
        median_of_sorted(sorted(distances)), deepest))
    return lines
