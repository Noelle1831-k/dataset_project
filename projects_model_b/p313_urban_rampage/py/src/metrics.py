"""Statistical rollups and canonical output formatters."""

OUTLIER_MARGIN = 15


def score_list(roster):
    """Collect scores in insertion order for statistics."""
    vals = []
    for vig in roster:
        vals.append(vig.score)
    return vals


def mean_score(vals):
    """Integer floor mean; zero for an empty sample."""
    if not vals:
        return 0
    total = 0
    for value in vals:
        total += value
    return total // len(vals)


def median_score(vals):
    """Lower-middle median for even samples, exact middle for odd."""
    if not vals:
        return 0
    ordered = sorted(vals)
    n = len(ordered)
    if n % 2 == 1:
        return ordered[n // 2]
    return ordered[(n - 1) // 2]


def percentile(vals, numerator, denominator):
    """Order-statistic percentile with a clamped index."""
    if not vals:
        return 0
    ordered = sorted(vals)
    idx = (len(ordered) * numerator) // denominator
    if idx >= len(ordered):
        idx = len(ordered) - 1
    return ordered[idx]


def outlier_count(vals):
    """Count scores strictly beyond mean plus the fixed margin."""
    if not vals:
        return 0
    limit = mean_score(vals) + OUTLIER_MARGIN
    count = 0
    for value in vals:
        if value > limit:
            count += 1
    return count


def render_rollup(reg):
    """Campaign-wide REPORT line with score statistics."""
    vals = score_list(reg.all())
    camp = reg.campaign
    return ["OK REPORT vigilantes=%d score=%d captures=%d heat=%d budget=%d mean=%d median=%d p90=%d outliers=%d"
            % (reg.count(), sum(vals), reg.total_captures(), reg.total_heat(), camp.budget,
               mean_score(vals), median_score(vals), percentile(vals, 9, 10), outlier_count(vals))]


def render_individual(vig):
    """Single-vigilante REPORT line including readiness status."""
    return ["OK REPORT id=%s skill=%d stealth=%d weapon=%d score=%d captures=%d heat=%d deployments=%d status=%s"
            % (vig.vid, vig.skill, vig.stealth, vig.weapon, vig.score,
               vig.captures, vig.heat, vig.deployments, vig.status())]
