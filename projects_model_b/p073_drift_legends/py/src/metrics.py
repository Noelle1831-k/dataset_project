"""Integer statistics and stable output formatters."""


def summarize(runs):
    """Compute count, sum, mean, median, extremes and grade totals."""
    scores = sorted(run.score for run in runs)
    count = len(scores)
    total = sum(scores)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0,
                "best": 0, "spread": 0, "legends": 0}
    middle = count // 2
    if count % 2 == 0:
        median = (scores[middle - 1] + scores[middle]) // 2
    else:
        median = scores[middle]
    legends = sum(1 for run in runs if run.grade == "LEGEND")
    return {
        "count": count,
        "total": total,
        "mean": total // count,
        "median": median,
        "best": scores[-1],
        "spread": scores[-1] - scores[0],
        "legends": legends,
    }


def render_report(stats):
    """Render the one-line aggregate report."""
    return (
        "OK REPORT count=%d total=%d mean=%d median=%d best=%d spread=%d legends=%d"
        % (stats["count"], stats["total"], stats["mean"], stats["median"],
           stats["best"], stats["spread"], stats["legends"])
    )


def render_filter(rows):
    """Render a filter result header followed by stable row records."""
    lines = ["OK FILTER count=%d" % len(rows)]
    for run in rows:
        lines.append(
            "ROW driver=%s car=%s score=%d class=%s"
            % (run.driver, run.car, run.score, run.grade)
        )
    return lines


def render_board(rows):
    """Render a leaderboard with one-based ranks."""
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    position = 1
    for run in rows:
        lines.append("RANK pos=%d driver=%s score=%d" % (position, run.driver, run.score))
        position += 1
    return lines
