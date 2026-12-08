"""Integer statistical rollups and canonical output formatting."""


def calculate(racers: list) -> dict:
    """Compute all report fields without floating-point arithmetic."""
    values = sorted(racer.points for racer in racers)
    count = len(values)
    total = sum(values)
    if count == 0:
        return {"count": 0, "mean_x10": 0, "median": 0, "p90": 0, "outliers": 0, "top": "none"}
    mean_x10 = total * 10 // count
    median = values[(count - 1) // 2]
    p90_index = ((9 * count + 9) // 10) - 1
    p90 = values[max(0, min(count - 1, p90_index))]
    outliers = 0
    for value in values:
        if value * count > 2 * total:
            outliers += 1
    top = min(racers, key=lambda racer: (-racer.points, racer.ident)).ident
    return {
        "count": count,
        "mean_x10": mean_x10,
        "median": median,
        "p90": p90,
        "outliers": outliers,
        "top": top,
    }


def render_row(racer) -> str:
    """Render one stable, key=value garage row."""
    return (
        f"ROW id={racer.ident} car={racer.car} speed={racer.speed} grip={racer.grip} "
        f"runs={racer.runs} points={racer.points} best={racer.best} status={racer.status()}"
    )


def render_report(summary: dict, total_runs: int, total_points: int) -> list:
    """Render the fixed REPORT field order and terminating END."""
    return [
        f"RACERS {summary['count']}",
        f"RUNS {total_runs}",
        f"POINTS {total_points}",
        f"MEAN_X10 {summary['mean_x10']}",
        f"MEDIAN {summary['median']}",
        f"P90 {summary['p90']}",
        f"OUTLIERS {summary['outliers']}",
        f"TOP {summary['top']}",
        "END",
    ]
