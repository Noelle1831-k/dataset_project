"""Integer score computation, aggregate statistics and line formatters."""


def score_run(run):
    """Compute the canonical non-negative expedition score."""
    distance = abs(run.exit_r - run.pos_r) + abs(run.exit_c - run.pos_c)
    progress = max(0, 1200 - distance * 35)
    base = 400 + run.level * 80
    if run.status == "ESCAPED":
        bonus = 600
    elif run.status == "EXHAUSTED":
        bonus = -250
    else:
        bonus = 0
    raw = base + progress + run.energy * 2 - run.traps * 30 + bonus
    return max(0, raw)


def mean_value(values):
    """Return a floor integer mean, or zero for an empty population."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_value(values):
    """Return the lower median as an exact integer."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile(values, percent):
    """Return the nearest-rank percentile, clamped to the population."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100 - 1
    rank = max(0, min(rank, len(ordered) - 1))
    return ordered[rank]


def count_outliers(values, median_steps):
    """Count runs whose steps exceed twice the lower-median threshold."""
    if not values:
        return 0
    return sum(1 for value in values if value > median_steps * 2)


def format_ranking(ranked):
    """Render score/run pairs as a compact comma-separated leaderboard."""
    if not ranked:
        return "none"
    return ",".join("R%d:%d" % (run.run_id, value) for value, run in ranked)
