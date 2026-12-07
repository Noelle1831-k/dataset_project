"""Exact integer aggregates, prevention scoring and stats reports."""


def summarize(injuries):
    """Return (count, avg_severity, total_days, avg_recovery) with floor division."""
    count = len(injuries)
    severity_sum = 0
    days_sum = 0
    recovery_sum = 0
    for record in injuries:
        severity_sum += record.severity
        days_sum += record.days
        recovery_sum += record.recovery
    if count == 0:
        return 0, 0, 0, 100
    return count, severity_sum // count, days_sum, recovery_sum // count


def score_of(athlete, injuries):
    """Non-negative prevention score using plan value and injury burden."""
    count, avg_severity, days, avg_recovery = summarize(injuries)
    severity_sum = 0
    for record in injuries:
        severity_sum += record.severity
    raw = athlete.level * 100 + avg_recovery * 2 + athlete.plan_value // 10
    raw = raw - severity_sum * 25 - days // 2
    if raw > 0:
        return raw
    return 0


def stats_line(state):
    """Global report over every entity currently stored."""
    injuries = []
    for iid in state.injuries:
        injuries.append(state.injuries[iid])
    count, avg_severity, days, avg_recovery = summarize(injuries)
    if count == 0:
        avg_recovery = 0
    return "STATS %d %d %d %d %d %d" % (
        state.athlete_count(),
        state.exercise_count(),
        count,
        avg_severity,
        avg_recovery,
        days,
    )
