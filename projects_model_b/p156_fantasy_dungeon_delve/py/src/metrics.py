"""Statistical rollups and canonical output formatters."""
from search import filled_rooms, filter_rooms


def rollup(dungeon):
    """Threat/reward aggregates for one dungeon blueprint."""
    rooms = filled_rooms(dungeon)
    filled = len(rooms)
    threat_sum = 0
    reward_sum = 0
    for _slot, room in rooms:
        threat_sum += room.threat
        reward_sum += room.reward
    if filled == 0:
        threat_avg = 0
        reward_avg = 0
    else:
        threat_avg = threat_sum // filled
        reward_avg = reward_sum // filled
    return {
        "depth": dungeon.depth,
        "filled": filled,
        "threat_sum": threat_sum,
        "reward_sum": reward_sum,
        "threat_avg": threat_avg,
        "reward_avg": reward_avg,
    }


def balance_bp(threat_sum, reward_sum):
    """Risk share of the design in basis points (0..10000)."""
    total = threat_sum + reward_sum
    if total == 0:
        return 0
    return threat_sum * 10000 // total


def risky_count(dungeon, threshold):
    """Rooms flagged by the danger alert policy."""
    return len(filter_rooms(dungeon, threshold, 100))


def mean_score(scores):
    """Integer arithmetic mean, 0 for an empty series."""
    total = 0
    count = 0
    for value in scores:
        total += value
        count += 1
    if count == 0:
        return 0
    return total // count


def median_score(scores):
    """Integer median: middle element, or floor of the two middles."""
    if not scores:
        return 0
    ordered = sorted(scores)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def fmt_state(dungeon):
    """One-line state summary."""
    return (
        "STATE %s depth=%d gold=%d runs=%d score=%d cleared=%d filled=%d"
        % (
            dungeon.ident,
            dungeon.depth,
            dungeon.gold,
            dungeon.runs,
            dungeon.last_score,
            dungeon.total_cleared,
            dungeon.filled_count(),
        )
    )


def fmt_stats(counts):
    """Global counters line built from a plain dict."""
    if counts["best"] is None:
        best = "-"
        best_score = 0
    else:
        best = counts["best"]
        best_score = counts["best_score"]
    return (
        "STATS dungeons=%d runs=%d cleared=%d best=%s best_score=%d mean=%d median=%d"
        % (
            counts["dungeons"],
            counts["runs"],
            counts["cleared"],
            best,
            best_score,
            counts["mean"],
            counts["median"],
        )
    )
