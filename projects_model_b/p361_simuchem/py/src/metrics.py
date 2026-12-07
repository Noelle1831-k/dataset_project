"""Statistical rollups and canonical report formatting."""

from search import top_k, filter_range


def mean_floor(values):
    """Integer mean with a zero-safe caller."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_floor(values):
    """Lower-middle integer median without floating point."""
    ordered = sorted(values)
    if not ordered:
        return 0
    middle = (len(ordered) - 1) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle] + ordered[middle + 1]) // 2


def percentile_nearest(values, percent):
    """Nearest-rank percentile over a sorted non-empty sample."""
    ordered = sorted(values)
    if not ordered:
        return 0
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def outlier_count(values):
    """Count samples outside the integer 1.5-IQR fences."""
    ordered = sorted(values)
    if len(ordered) < 4:
        return 0
    q1 = ordered[(len(ordered) - 1) // 4]
    q3 = ordered[(3 * (len(ordered) - 1)) // 4]
    spread = q3 - q1
    low_fence = q1 - (3 * spread) // 2
    high_fence = q3 + (3 * spread) // 2
    total = 0
    for value in ordered:
        if value < low_fence or value > high_fence:
            total += 1
    return total


def summary_lines(reactions, total_runs):
    """Render aggregate experiment health on one canonical line."""
    scores = [item.score for item in reactions]
    yields = [item.last_yield for item in reactions]
    return ["SUMMARY count=%d runs=%d avg_yield=%d avg_score=%d"
            % (len(reactions), total_runs, mean_floor(yields), mean_floor(scores))]


def stats_lines(reactions):
    """Render distribution statistics with fixed key order."""
    scores = [item.score for item in reactions]
    return ["STATS n=%d min=%d max=%d mean=%d median=%d p90=%d outliers=%d"
            % (len(scores), min(scores) if scores else 0,
               max(scores) if scores else 0, mean_floor(scores),
               median_floor(scores), percentile_nearest(scores, 90),
               outlier_count(scores))]


def top_lines(reactions, k):
    """Render a canonical leaderboard and its coverage footer."""
    entries = top_k(reactions, k)
    lines = []
    for entry in entries:
        item = entry.item
        lines.append("TOP rank=%d id=%s score=%d yield=%d runs=%d"
                     % (entry.position, item.ident, item.score,
                        item.last_yield, item.runs))
    lines.append("TOP shown=%d total=%d" % (len(entries), len(reactions)))
    return lines


def range_lines(reactions, low, high):
    """Render an inclusive score filter followed by a coverage footer."""
    matches = filter_range(reactions, low, high)
    lines = []
    for index, item in enumerate(matches, start=1):
        lines.append("MATCH rank=%d id=%s score=%d yield=%d"
                     % (index, item.ident, item.score, item.last_yield))
    lines.append("RANGE matches=%d total=%d" % (len(matches), len(reactions)))
    return lines
