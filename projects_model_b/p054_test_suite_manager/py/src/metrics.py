"""Integer statistical rollups and protocol line formatters."""

import domain


def mean(values):
    """Floor mean of a non-negative integer sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle median, integer only."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile(values, pct):
    """Nearest-rank percentile using an integer rank index."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (pct * len(ordered) + 99) // 100 - 1
    if rank < 0:
        rank = 0
    if rank >= len(ordered):
        rank = len(ordered) - 1
    return ordered[rank]


def average_score(cases):
    """Mean case score in basis points."""
    if not cases:
        return 0
    total = 0
    for case in cases:
        total += case.score()
    return total // len(cases)


def format_summary(suite, cases):
    """Render the RUN summary line for one suite."""
    counts = {}
    for status in domain.STATUS_WORDS:
        counts[status] = 0
    for case in cases:
        counts[case.status] += 1
    return ("SUMMARY suite=%s taken=%d pass=%d fail=%d skip=%d block=%d pending=%d score=%d"
            % (suite, len(cases), counts["PASS"], counts["FAIL"], counts["SKIP"],
               counts["BLOCK"], counts["PENDING"], average_score(cases)))


def format_report(registry, ranking):
    """Render the global REPORT line plus the top suite ranking."""
    counts = registry.status_counts()
    durations = []
    for case in registry.all_cases():
        durations.append(case.duration_ms)
    lines = ["REPORT cases=%d suites=%d pass=%d fail=%d skip=%d block=%d pending=%d "
             "mean=%d median=%d p95=%d score=%d"
             % (registry.total(), len(ranking), counts["PASS"], counts["FAIL"],
                counts["SKIP"], counts["BLOCK"], counts["PENDING"],
                mean(durations), median(durations), percentile(durations, 95),
                average_score(registry.all_cases()))]
    for name, count, score in ranking[:5]:
        lines.append("SUITE %s cases=%d score=%d" % (name, count, score))
    return lines
