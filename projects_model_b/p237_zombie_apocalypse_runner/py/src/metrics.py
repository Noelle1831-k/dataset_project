"""Statistical rollups over the registry plus canonical output rendering."""
from domain import STATUS_ACTIVE, STATUS_DOWNED, STATUS_EXTRACTED

LOW_HEALTH = 25


def median(values):
    """Integer median; even counts average the two middle values."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile(values, pct):
    """Nearest-rank style percentile using integer index math."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (pct * (len(ordered) - 1)) // 100
    return ordered[index]


def summarize(runners):
    """Aggregate counters, distance rollups and score totals."""
    total = len(runners)
    distances = [runner.distance for runner in runners]
    counts = {STATUS_ACTIVE: 0, STATUS_DOWNED: 0, STATUS_EXTRACTED: 0}
    kills_total = 0
    supplies_total = 0
    score_total = 0
    best_score = 0
    for runner in runners:
        counts[runner.status] += 1
        kills_total += runner.kills
        supplies_total += runner.supplies
        score_total += runner.score
        if runner.score > best_score:
            best_score = runner.score
    distance_total = sum(distances)
    return {
        "total": total,
        "active": counts[STATUS_ACTIVE],
        "downed": counts[STATUS_DOWNED],
        "extracted": counts[STATUS_EXTRACTED],
        "distance_total": distance_total,
        "distance_avg": distance_total // total if total else 0,
        "distance_median": median(distances),
        "distance_p90": percentile(distances, 90),
        "kills_total": kills_total,
        "supplies_total": supplies_total,
        "score_total": score_total,
        "best_score": best_score,
    }


def render_report(summary, board):
    """REPORT + STATS header followed by ranked leaderboard lines."""
    lines = [
        "REPORT total={} active={} downed={} extracted={}".format(
            summary["total"], summary["active"], summary["downed"], summary["extracted"]),
        "STATS distance_total={} distance_avg={} distance_median={} distance_p90={} "
        "kills_total={} supplies_total={} score_total={} best_score={}".format(
            summary["distance_total"], summary["distance_avg"], summary["distance_median"],
            summary["distance_p90"], summary["kills_total"], summary["supplies_total"],
            summary["score_total"], summary["best_score"]),
    ]
    for index, runner in enumerate(board):
        lines.append("LEADERBOARD rank={} runner={} score={} dist={} kills={}".format(
            index + 1, runner.rid, runner.score, runner.distance, runner.kills))
    return lines


def render_filter(hits):
    """One FILTER line per match plus the total count."""
    lines = []
    for runner in hits:
        lines.append("FILTER runner={} class={} status={} dist={} score={}".format(
            runner.rid, runner.archetype, runner.status, runner.distance, runner.score))
    lines.append("TOTAL matches={}".format(len(hits)))
    return lines


def render_inspect(runner):
    """Detailed single-runner view with the low-health alert flag."""
    alert = "LOW" if runner.health <= LOW_HEALTH else "OK"
    return ("INSPECT runner={} class={} status={} pace={} health={} stamina={} supplies={} "
            "dist={} kills={} score={} alert={}").format(
                runner.rid, runner.archetype, runner.status, runner.pace, runner.health,
                runner.stamina, runner.supplies, runner.distance, runner.kills,
                runner.score, alert)
