"""Integer statistical rollups and their canonical output formatter."""
from domain import STATUS_ACTIVE, STATUS_FINISHED, STATUS_LOW, STATUS_READY


def summarize(racers):
    """Compute count, lower median, mean, range, and status totals."""
    values = sorted(racer.distance for racer in racers)
    count = len(values)
    totals = {
        STATUS_READY: 0,
        STATUS_ACTIVE: 0,
        STATUS_LOW: 0,
        STATUS_FINISHED: 0,
    }
    for racer in racers:
        if racer.status in totals:
            totals[racer.status] += 1
    if count == 0:
        return {
            "count": 0, "mean": 0, "median": 0, "min": 0, "max": 0,
            "ready": 0, "active": 0, "low": 0, "finished": 0,
        }
    total_distance = 0
    for value in values:
        total_distance += value
    return {
        "count": count,
        "mean": total_distance // count,
        "median": values[(count - 1) // 2],
        "min": values[0],
        "max": values[-1],
        "ready": totals[STATUS_READY],
        "active": totals[STATUS_ACTIVE],
        "low": totals[STATUS_LOW],
        "finished": totals[STATUS_FINISHED],
    }


def render_stats(summary):
    """Render a stable STATS line from a summarized leaderboard."""
    return (
        f"STATS count={summary['count']} mean={summary['mean']} "
        f"median={summary['median']} min={summary['min']} max={summary['max']} "
        f"ready={summary['ready']} active={summary['active']} "
        f"low={summary['low']} finished={summary['finished']}"
    )
