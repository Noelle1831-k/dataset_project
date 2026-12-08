"""Statistical rollups and canonical protocol line formatting."""

from domain import METRICS, performance_band


def compute_report(player, updates):
    """Build integer-only summary statistics for one athlete."""
    total = player.total()
    ordered = sorted(player.metrics[key] for key in METRICS)
    values = [player.metrics[key] for key in METRICS]
    return {
        "total": total,
        "mean": total // len(METRICS),
        "median": ordered[len(ordered) // 2],
        "spread": ordered[-1] - ordered[0],
        "best": player.best_metric(),
        "band": performance_band(total),
        "updates": updates,
        "values": values,
    }


def render_report(player, stats):
    """Format the complete REPORT response."""
    speed, agility, accuracy = stats["values"]
    return (
        f"OK REPORT player={player.name} sport={player.sport} "
        f"speed={speed} agility={agility} accuracy={accuracy} "
        f"total={stats['total']} mean={stats['mean']} median={stats['median']} "
        f"spread={stats['spread']} best={stats['best']} "
        f"band={stats['band']} updates={stats['updates']}"
    )


def render_filter(metric, minimum, sport, limit, matched, entries):
    """Format the FILTER response with normalized arguments."""
    return (
        f"OK FILTER metric={metric} min={minimum} sport={sport} limit={limit} "
        f"matched={matched} entries={entries}"
    )


def render_leaderboard(metric, top, available, entries):
    """Format the LEADERBOARD response."""
    return f"OK LEADERBOARD metric={metric} top={top} available={available} entries={entries}"
