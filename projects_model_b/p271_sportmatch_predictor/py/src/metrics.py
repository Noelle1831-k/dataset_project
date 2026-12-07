"""Statistical rollups plus the canonical stdout line formatters."""
from domain import BASIS, STATUS_PENDING, STATUS_PREDICTED, STATUS_RESOLVED
import search


def mean_of(values):
    """Non-negative integer floor mean; zero for an empty sequence."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Lower-middle average for even counts, using exact integer division."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile with an index clamped into range."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * 90) // 100
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def format_prediction(match):
    """Single PREDICT success line."""
    return "PREDICT %s HOME=%d DRAW=%d AWAY=%d PICK=%s CONF=%d" % (
        match.mid, match.p_home, match.p_draw, match.p_away, match.pick, match.conf)


def format_result(match):
    """Single RESULT success line."""
    return "RESULT %s OUTCOME=%s SCORE=%d HIT=%d" % (
        match.mid, match.outcome, match.score, match.hit)


def format_report(match):
    """Five-line reasoning report for one fixture."""
    lines = ["REPORT " + match.mid,
             "SPORT=%s HOME=%s AWAY=%s STATUS=%s" % (match.sport, match.home, match.away, match.status),
             "FORM_HOME=%d FORM_AWAY=%d ADVANTAGE=%d H2H=%d" % (
                 match.form_home, match.form_away, match.advantage, match.h2h)]
    if match.status == STATUS_PENDING:
        lines.append("PROB PENDING")
        lines.append("PICK=NONE CONF=0")
    else:
        lines.append("PROB HOME=%d DRAW=%d AWAY=%d" % (match.p_home, match.p_draw, match.p_away))
        lines.append("PICK=%s CONF=%d" % (match.pick, match.conf))
    return lines


def format_stats(registry):
    """Four-line aggregate block over the whole registry."""
    counts = registry.counts()
    scored = search.scored_matches(registry)
    probabilities = [match.p_home for match in scored]
    resolved = [match for match in registry.all_matches() if match.status == STATUS_RESOLVED]
    hits = 0
    for match in resolved:
        hits += match.hit
    scores = [match.score for match in resolved]
    hit_rate = 0
    if resolved:
        hit_rate = hits * BASIS // len(resolved)
    best = search.best_resolved(registry)
    lines = ["STATS MATCHES=%d PENDING=%d PREDICTED=%d RESOLVED=%d" % (
        registry.count(), counts[STATUS_PENDING],
        counts[STATUS_PREDICTED], counts[STATUS_RESOLVED]),
             "MEAN_HOME=%d MEDIAN_HOME=%d P90_HOME=%d" % (
                 mean_of(probabilities), median_of(probabilities), percentile90(probabilities)),
             "HITS=%d HIT_RATE=%d MEAN_SCORE=%d" % (hits, hit_rate, mean_of(scores)),
             "BEST=" + (best.mid if best is not None else "NONE")]
    return lines
