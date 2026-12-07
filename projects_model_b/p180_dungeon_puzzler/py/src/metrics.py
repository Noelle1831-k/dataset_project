"""Statistical rollups and canonical output formatters."""


def render_row(room):
    """One canonical ROW line for a filtered room."""
    return "ROW id={0} tier={1} reward={2} state={3} hints={4} payout={5}".format(
        room.id, room.tier, room.reward, room.state, room.hints, room.payout
    )


def compute_metrics(values):
    """Compute integer payout metrics over an ascending payout list."""
    count = len(values)
    if count == 0:
        return {"count": 0, "mean_x100": 0, "median": 0, "p90": 0, "max": 0, "min": 0}
    total = 0
    for value in values:
        total += value
    mid = count // 2
    if count % 2 == 1:
        median = values[mid]
    else:
        median = (values[mid - 1] + values[mid]) // 2
    p90_index = ((count - 1) * 90) // 100
    return {
        "count": count,
        "mean_x100": (total * 100) // count,
        "median": median,
        "p90": values[p90_index],
        "max": values[count - 1],
        "min": values[0],
    }


def render_metric(metrics):
    """Format the METRIC summary line."""
    return "METRIC count={0} mean_x100={1} median={2} p90={3} max={4} min={5}".format(
        metrics["count"],
        metrics["mean_x100"],
        metrics["median"],
        metrics["p90"],
        metrics["max"],
        metrics["min"],
    )


def render_filter(rooms):
    """Render the FILTER header plus one row per selected room."""
    lines = ["OK FILTER count={0}".format(len(rooms))]
    for room in rooms:
        lines.append(render_row(room))
    return lines


def render_stats(repo):
    """Render run counters and payout metrics as two canonical lines."""
    solved, open_rooms, locked = repo.counts()
    head = (
        "OK STATS rooms={0} solved={1} open={2} locked={3} score={4} turns={5}"
        " hp={6} maxhp={7}"
    ).format(
        len(repo.rooms), solved, open_rooms, locked, repo.score, repo.turns,
        repo.hp, repo.maxhp,
    )
    values = [room.payout for room in repo.rooms.values() if room.state == "SOLVED"]
    values.sort()
    return [head, render_metric(compute_metrics(values))]
