"""Exact integer score rollups and leaderboard output summaries."""

from domain import CLEARED, TRAPPED


def score_parts(state):
    """Compute the deterministic integer score decomposition."""
    base = 100 * len(state.collected)
    efficiency = max(0, 300 - 4 * state.ticks)
    completion = 200 if state.status == CLEARED else 0
    penalty = 150 if state.status == TRAPPED else 0
    total = max(0, base + efficiency + completion - penalty)
    return {
        "score": total,
        "base": base,
        "efficiency": efficiency,
        "completion": completion,
        "penalty": penalty,
    }


def median_int(values):
    """Return a floor median without floating-point arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_int(values, percent):
    """Return a nearest-rank integer percentile."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def summarize(rows):
    """Summarize visible leaderboard scores using floor arithmetic."""
    scores = [row["score"] for row in rows]
    if not scores:
        return {"mean": 0, "median": 0, "p90": 0, "count": 0}
    mean = sum(scores) // len(scores)
    return {
        "mean": mean,
        "median": median_int(scores),
        "p90": percentile_int(scores, 90),
        "count": len(scores),
    }


def format_header(rows):
    """Render the leaderboard header from score aggregates."""
    stats = summarize(rows)
    return (f"LEADERBOARD results={stats['count']} mean={stats['mean']} "
            f"median={stats['median']} p90={stats['p90']}")


def format_row(rank, row):
    """Render one canonical leaderboard entry."""
    return (f"{rank} id={row['id']} score={row['score']} ticks={row['ticks']} "
            f"moves={row['moves']} stars={row['stars']}")
