"""Statistical rollups and canonical report formatters."""


def mean(values):
    """Integer arithmetic mean; an empty sample is zero."""
    return sum(values) // len(values) if values else 0


def median(values):
    """Exact lower-middle median for sorted non-negative integers."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest lower rank percentile, computed without float arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def summarize(registry):
    """Aggregate totals plus distribution statistics over scored rivals."""
    rivals = list(registry.rivals.values())
    totals = [rival["total"] for rival in rivals if rival["runs"] > 0]
    average = mean(totals)
    return {
        "rivals": len(rivals),
        "scored": len(totals),
        "runs": registry.run_total(),
        "total": sum(totals),
        "best": max(totals) if totals else 0,
        "mean": average,
        "median": median(totals),
        "p90": percentile(totals, 90),
        "outliers": sum(1 for value in totals if value > 2 * average),
    }


def format_stats(summary):
    """Render one stable STATS line from a summary mapping."""
    return (
        "STATS rivals={rivals} scored={scored} runs={runs} total={total} "
        "best={best} mean={mean} median={median} p90={p90} outliers={outliers}"
    ).format(**summary)


def format_board(rows, eligible):
    """Render the board header followed by fixed-order rank rows."""
    lines = ["BOARD count={0} eligible={1}".format(len(rows), eligible)]
    for index, rival in enumerate(rows, start=1):
        lines.append(
            "RANK rank={0} id={1} total={2} best={3} runs={4}".format(
                index, rival["id"], rival["total"], rival["best"], rival["runs"]
            )
        )
    return lines
