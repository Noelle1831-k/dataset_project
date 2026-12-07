"""Statistical rollups, integer scoring and canonical output formatters."""
from domain import CLASS_ELITE, CLASS_NOMINAL, CLASS_SPARSE, density_bonus

SCORE_CAP = 10000
STABILITY_UNIT = 60
ACTIVITY_UNIT = 700
ALERT_THRESHOLD = 7000
ELITE_THRESHOLD = 8000
P90_PERCENT = 90


def stability_score(session):
    """Stability basis points: wide spreads lose 60 points per unit."""
    penalty = session.spread() * STABILITY_UNIT
    if penalty > SCORE_CAP:
        penalty = SCORE_CAP
    return SCORE_CAP - penalty


def activity_score(session):
    """Activity basis points from trial count plus the full-session bonus."""
    raw = len(session.trials) * ACTIVITY_UNIT + density_bonus(len(session.trials))
    if raw > SCORE_CAP:
        raw = SCORE_CAP
    return raw


def score_session(session):
    """Mean of the three non-negative basis-point components, floored."""
    total = session.calibration + stability_score(session) + activity_score(session)
    return total // 3


def alert_class(session):
    """Classify a session for the alert trailer."""
    if not session.trials:
        return CLASS_SPARSE
    if score_session(session) >= ELITE_THRESHOLD:
        return CLASS_ELITE
    return CLASS_NOMINAL


def percentile_index(count, percent):
    """Lower percentile index, integer only."""
    if count <= 0:
        return 0
    return ((count - 1) * percent) // 100


def rollup(registry):
    """Global statistics over every registered session."""
    sessions = registry.sessions()
    scores = []
    for session in sessions:
        scores.append(score_session(session))
    ordered = sorted(scores)
    count = len(ordered)
    total = 0
    for value in scores:
        total += value
    stats = {
        "sessions": count,
        "trials": registry.total_trials(),
        "outliers": registry.total_outliers(),
        "mean": 0,
        "median": 0,
        "p90": 0,
    }
    if count > 0:
        stats["mean"] = total // count
        stats["median"] = ordered[(count - 1) // 2]
        stats["p90"] = ordered[percentile_index(count, P90_PERCENT)]
    return stats


def format_scan_row(session):
    """SCAN row: sid, domain, score, median, trial count."""
    return "S %s %s %d %d %d" % (
        session.sid,
        session.domain,
        score_session(session),
        session.median(),
        len(session.trials),
    )


def format_rank_row(position, session):
    """RANK row: position, sid, score, calibration."""
    return "R %d %s %d %d" % (
        position,
        session.sid,
        score_session(session),
        session.calibration,
    )


def format_stats(registry):
    """Two STATS lines: global aggregate then the per-domain census."""
    stats = rollup(registry)
    counts = registry.counts_by_domain()
    aggregate = "STATS sessions=%d trials=%d mean=%d median=%d p90=%d outliers=%d" % (
        stats["sessions"],
        stats["trials"],
        stats["mean"],
        stats["median"],
        stats["p90"],
        stats["outliers"],
    )
    census = "DOMAIN physics=%d chemistry=%d biology=%d" % (
        counts["physics"],
        counts["chemistry"],
        counts["biology"],
    )
    return [aggregate, census]
