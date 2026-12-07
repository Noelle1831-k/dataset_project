"""Integer statistical rollups and canonical output formatting."""
from domain import MODE_PAST, MODE_PLANNED


def percentile(values, pct):
    """Nearest-rank percentile index over an ascending list."""
    if not values:
        return 0
    index = (len(values) * pct) // 100
    if index >= len(values):
        index = len(values) - 1
    return values[index]


def summarize(registry):
    """Build the aggregate report dictionary, all-integer arithmetic."""
    trips = registry.all()
    scores = sorted(trip.score for trip in trips)
    count = len(scores)
    total = sum(scores)
    mean = total // count if count else 0
    if count == 0:
        median = 0
    elif count % 2 == 1:
        median = scores[count // 2]
    else:
        median = (scores[count // 2 - 1] + scores[count // 2]) // 2
    days_total, budget_total = registry.totals()
    return {
        "count": count,
        "planned": registry.count_mode(MODE_PLANNED),
        "past": registry.count_mode(MODE_PAST),
        "days_total": days_total,
        "budget_total": budget_total,
        "score_mean": mean,
        "score_median": median,
        "score_p90": percentile(scores, 90),
        "score_max": scores[-1] if count else 0,
        "score_min": scores[0] if count else 0,
    }


def render_report(stats):
    """One canonical REPORT line from the stats dictionary."""
    keys = ("count", "planned", "past", "days_total", "budget_total",
            "score_mean", "score_median", "score_p90", "score_max", "score_min")
    body = " ".join("%s=%d" % (key, stats[key]) for key in keys)
    return "REPORT " + body


def render_row(trip):
    return ("ROW id=%s dest=%s days=%d budget=%d mode=%s score=%d"
            % (trip.trip_id, trip.dest, trip.days, trip.budget, trip.mode, trip.score))
