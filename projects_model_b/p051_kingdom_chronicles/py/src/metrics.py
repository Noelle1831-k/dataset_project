"""Statistical rollups, outlier detection and canonical line formatters."""


def mean_int(values):
    """Floor integer mean; empty input yields zero."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_int(values):
    """Integer median; even counts average the two middle values with floor."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_floor(values, pct):
    """Nearest-rank-below percentile using floor indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (len(ordered) - 1) * pct // 100
    return ordered[rank]


def outlier_count(values):
    """Flag realms whose deviation reaches twice the mean absolute deviation."""
    if len(values) < 3:
        return 0
    mean = mean_int(values)
    spread = 0
    for value in values:
        spread += abs(value - mean)
    mad = spread // len(values)
    if mad == 0:
        return 0
    count = 0
    for value in values:
        if abs(value - mean) >= mad * 2:
            count += 1
    return count


def format_kingdom(kingdom):
    """One canonical KINGDOM line for a single realm."""
    return ("KINGDOM %s %s status=%s gold=%d grain=%d troops=%d score=%d territories=%d"
            % (kingdom.kid, kingdom.house, kingdom.status, kingdom.gold,
               kingdom.grain, kingdom.troops, kingdom.score(), kingdom.holdings()))


def format_assets(kingdom):
    """Asset level line, always in canonical slot order."""
    return ("ASSETS farm=%d barracks=%d market=%d wall=%d"
            % (kingdom.assets["farm"], kingdom.assets["barracks"],
               kingdom.assets["market"], kingdom.assets["wall"]))


def state_line(registry, journal):
    """Global counters over the live registry and the retained journal."""
    totals = registry.totals()
    return ("STATE kingdoms=%d turn=%d journal=%d gold=%d troops=%d"
            % (registry.size(), registry.turn, journal.size(),
               totals["gold"], totals["troops"]))


def score_line(scores):
    """Distribution summary used by the global REPORT path."""
    return ("SCORE mean=%d median=%d p90=%d max=%d min=%d outliers=%d"
            % (mean_int(scores), median_int(scores), percentile_floor(scores, 90),
               max(scores) if scores else 0, min(scores) if scores else 0,
               outlier_count(scores)))


def global_report(registry, journal, scores):
    """Complete REPORT payload without a kingdom id."""
    return [state_line(registry, journal), score_line(scores),
            "END REPORT kingdoms=%d" % registry.size()]
