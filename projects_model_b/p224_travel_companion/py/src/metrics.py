"""Statistical rollups and canonical output formatters."""

from domain import MAX_BPS


def mean_bps(scores):
    """Integer floor mean of a score list."""
    if not scores:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def median_bps(scores):
    """Lower-middle integer median for even counts."""
    if not scores:
        return 0
    ordered = sorted(scores)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_bps(scores, pct):
    """Index-based percentile using ((n-1)*pct)//100."""
    if not scores:
        return 0
    ordered = sorted(scores)
    index = ((len(ordered) - 1) * pct) // 100
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def spread_bps(scores):
    """(min, max) pair, both zero for an empty sample."""
    if not scores:
        return 0, 0
    return min(scores), max(scores)


def outlier_ids(registry, low, high):
    """Ids whose score falls outside the inclusive band."""
    found = []
    for trip in registry.items.values():
        if trip.score < low or trip.score > high:
            found.append(trip_id_of(trip))
    return sorted(found)


def trip_id_of(trip):
    """Small accessor used by outlier scans."""
    return trip.trip_id


def compute_report(registry):
    """Aggregate rollup dict consumed by the REPORT renderer."""
    trips = registry.ordered()
    scores = [trip.score for trip in trips]
    lowest, highest = spread_bps(scores)
    return {
        "count": len(trips),
        "dist_total": registry.dist_total,
        "mins_total": registry.mins_total,
        "budget_total": registry.budget_total,
        "burned": registry.closed_budget(),
        "score_mean": mean_bps(scores),
        "score_median": median_bps(scores),
        "score_p90": percentile_bps(scores, 90),
        "score_min": lowest,
        "score_max": highest,
    }


REPORT_KEYS = (
    "count",
    "dist_total",
    "mins_total",
    "budget_total",
    "burned",
    "score_mean",
    "score_median",
    "score_p90",
    "score_min",
    "score_max",
)


def render_report(stats):
    """Render the single canonical REPORT line."""
    parts = ["REPORT"]
    for key in REPORT_KEYS:
        parts.append("%s=%d" % (key, stats.get(key, 0)))
    return " ".join(parts)


def render_trip(trip):
    """Render one canonical TRIP record line."""
    return (
        "TRIP id=%d name=%s route=%s dist=%d mins=%d budget=%d status=%s score=%d"
        % (
            trip.trip_id,
            trip.name,
            trip.route,
            trip.dist,
            trip.mins,
            trip.budget,
            trip.status,
            trip.score,
        )
    )


def render_rank(rank, trip):
    """Render one LEADERBOARD rank line."""
    return "RANK rank=%d id=%d name=%s score=%d" % (
        rank,
        trip.trip_id,
        trip.name,
        min(trip.score, MAX_BPS),
    )


def render_inspect(trip, depth):
    """Render one INSPECT record line with journal depth."""
    return "%s depth=%d" % (render_trip(trip), depth)
