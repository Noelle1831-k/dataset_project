"""Statistical rollups, aggregates and canonical output formatting."""

from domain import MODES, efficiency


def route_line(route):
    """Render one canonical ROUTE row."""
    return "ROUTE id=%s mode=%s dist=%d dur=%d cost=%d score=%d" % (
        route.rid,
        route.mode,
        route.dist_m,
        route.dur_min,
        route.cost_cents,
        efficiency(route),
    )


def score_list(routes):
    """Collect efficiency scores for every route."""
    scores = []
    for route in routes:
        scores.append(efficiency(route))
    return scores


def mean_score(scores):
    """Integer floor mean, zero for an empty sample."""
    if not scores:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def median_score(scores):
    """Floor median; even counts average the two central values."""
    if not scores:
        return 0
    ordered = sorted(scores)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_score(scores, pct):
    """Nearest-rank percentile using integer index arithmetic."""
    if not scores:
        return 0
    ordered = sorted(scores)
    index = ((len(ordered) - 1) * pct) // 100
    return ordered[index]


def report_lines(registry):
    """Build the REPORT aggregate plus the per-mode counter line."""
    routes = registry.ordered()
    scores = score_list(routes)
    dist, dur, cost = registry.totals()
    header = "REPORT count=%d dist=%d dur=%d cost=%d mean=%d median=%d p90=%d" % (
        len(routes),
        dist,
        dur,
        cost,
        mean_score(scores),
        median_score(scores),
        percentile_score(scores, 90),
    )
    parts = []
    for mode in MODES:
        parts.append("%s=%d" % (mode, registry.mode_total(mode)))
    return [header, "MODES " + " ".join(parts)]


def inspect_lines(registry, rid):
    """Render a single route or a NOT_FOUND error."""
    route = registry.get(rid)
    if route is None:
        return ["ERR NOT_FOUND"]
    return [route_line(route)]
