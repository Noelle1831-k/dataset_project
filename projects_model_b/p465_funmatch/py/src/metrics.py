"""Integer statistical rollups and stable line-oriented output formatters."""


def basic_stats(players):
    """Compute count, floor mean, lower median, P90, and outlier count."""
    count = len(players)
    if count == 0:
        return {"count": 0, "avg": 0, "median": 0, "p90": 0, "outliers": 0}
    values = sorted(player.best_score for player in players)
    total = sum(values)
    average = total // count
    median = values[(count - 1) // 2]
    p90_index = (9 * count - 1) // 10
    threshold = average * 2 if average > 0 else 0
    outliers = sum(1 for value in values if value > threshold)
    return {
        "count": count,
        "avg": average,
        "median": median,
        "p90": values[p90_index],
        "outliers": outliers,
    }


def render_filter(players):
    """Render aggregate lines followed by canonically sorted matching rows."""
    stats = basic_stats(players)
    lines = [
        f"COUNT {stats['count']}",
        f"AVG {stats['avg']}",
        f"MEDIAN {stats['median']}",
        f"P90 {stats['p90']}",
        f"OUTLIERS {stats['outliers']}",
    ]
    for player in players:
        lines.append(
            f"ROW name={player.name} theme={player.theme} "
            f"difficulty={player.difficulty} best={player.best_score} "
            f"games={player.games}")
    return "\n".join(lines)


def render_leaderboard(ranked):
    """Render a ranked slice with one-based placement and stable columns."""
    lines = [f"TOP {len(ranked)}"]
    for index, player in enumerate(ranked, start=1):
        lines.append(
            f"RANK {index} name={player.name} score={player.best_score} "
            f"games={player.games}")
    return "\n".join(lines)
