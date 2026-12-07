"""Integer rollups (mean / median / p90 / hotspots) and line formatters."""

from domain import ZONES, is_made, zone_index

P90 = 90


def lower_median(values):
    """Lower median of an already sorted list, or 0 when empty."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def nearest_rank(values, percent):
    """Nearest-rank percentile of a sorted list, or 0 when empty."""
    if not values:
        return 0
    index = ((len(values) - 1) * percent) // 100
    return values[index]


def hot_zone(shots):
    """Zone with the most made shots; ties break to the lowest band."""
    counts = [0, 0, 0, 0, 0]
    for shot in shots:
        if is_made(shot):
            counts[zone_index(shot.dist)] += 1
    best = 0
    for idx in range(1, len(counts)):
        if counts[idx] > counts[best]:
            best = idx
    if counts[best] == 0:
        return "none"
    return ZONES[best]


def summarize(shots):
    """Aggregate attempts, makes, accuracy basis points and distance stats."""
    attempts = len(shots)
    made = 0
    total_dist = 0
    distances = []
    for shot in shots:
        total_dist += shot.dist
        distances.append(shot.dist)
        if is_made(shot):
            made += 1
    missed = attempts - made
    acc_bps = 0 if attempts == 0 else made * 10000 // attempts
    avg = 0 if attempts == 0 else total_dist // attempts
    distances.sort()
    return {
        "attempts": attempts,
        "made": made,
        "missed": missed,
        "acc_bps": acc_bps,
        "avg": avg,
        "median": lower_median(distances),
        "p90": nearest_rank(distances, P90),
        "hot": hot_zone(shots),
    }


def format_report(athlete, stats, alert):
    """Render the canonical one-line REPORT payload."""
    return (
        "REPORT athlete={0} sport={1} attempts={2} made={3} missed={4} "
        "acc_bps={5} avg={6} median={7} p90={8} hot={9} alert={10}"
    ).format(
        athlete.athlete_id,
        athlete.sport,
        stats["attempts"],
        stats["made"],
        stats["missed"],
        stats["acc_bps"],
        stats["avg"],
        stats["median"],
        stats["p90"],
        stats["hot"],
        alert,
    )


def format_leaderboard(metric, entries):
    """Render a leaderboard header followed by deterministic rank lines."""
    lines = ["LEADERBOARD metric={} entries={}".format(metric, len(entries))]
    for entry in entries:
        lines.append(
            "RANK {0} id={1} name={2} sport={3} attempts={4} made={5} acc_bps={6}".format(
                entry["rank"],
                entry["athlete_id"],
                entry["name"],
                entry["sport"],
                entry["attempts"],
                entry["made"],
                entry["acc_bps"],
            )
        )
    return lines


def format_update(payload):
    """Render a successful UPDATE acknowledgement."""
    return "OK UPDATE shot={} dist={} outcome={}".format(
        payload["shot"], payload["dist"], payload["outcome"]
    )
