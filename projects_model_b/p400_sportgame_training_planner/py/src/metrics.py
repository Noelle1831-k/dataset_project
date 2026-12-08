"""Statistical rollups and canonical output formatters."""
from domain import COMPLETED


def band_for_total(total):
    """Classify lifetime load using inclusive lower, exclusive upper bands."""
    if total < 100:
        return "ROOKIE"
    if total < 300:
        return "STEADY"
    if total < 600:
        return "STRONG"
    return "ELITE"


def summarize(athlete, plans):
    """Compute deterministic score summaries from completed plans."""
    scores = [
        plan.score for plan in plans
        if plan.athlete_id == athlete.athlete_id and plan.status == COMPLETED
    ]
    count = len(scores)
    total = sum(scores)
    average = total // count if count else 0
    best = max(scores) if scores else 0
    ordered = sorted(scores)
    if not ordered:
        median = 0
    elif count % 2:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    return {
        "sessions": count,
        "total": total,
        "avg": average,
        "best": best,
        "median": median,
        "band": band_for_total(total),
    }


def render_report(athlete, plans):
    """Render the single-line REPORT record."""
    stats = summarize(athlete, plans)
    return (
        "OK REPORT athlete=%s sport=%s sessions=%d total=%d avg=%d best=%d "
        "median=%d fatigue=%d band=%s"
        % (athlete.athlete_id, athlete.sport, stats["sessions"],
           stats["total"], stats["avg"], stats["best"], stats["median"],
           athlete.fatigue, stats["band"])
    )


def render_leaderboard(rows):
    """Render a header plus numbered ranked athlete rows."""
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    for index, athlete in enumerate(rows, start=1):
        lines.append(
            "#%d athlete=%s sport=%s total=%d sessions=%d"
            % (index, athlete.athlete_id, athlete.sport, athlete.total,
               athlete.completed)
        )
    return lines
