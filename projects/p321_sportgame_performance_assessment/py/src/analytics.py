"""Integer scoring, tier classification and aggregate statistics."""

SCORE_CAP = 10000


def bonus_of(goals, shots):
    """Shooting efficiency premium from on-target volume."""
    if shots <= 0:
        return 0
    return (goals * 1000) // shots


def penalty_of(minutes):
    """Fatigue penalty for overloaded minutes, impact penalty for cameos."""
    if minutes > 90:
        extra = minutes - 90
        return min(250, extra * 5)
    if minutes < 30:
        short = 30 - minutes
        return min(150, short * 5)
    return 0


def score_of(goals, assists, minutes, shots):
    """Deterministic basis-point assessment clamped into [0, 10000]."""
    raw = goals * 420 + assists * 180 + shots * 45
    raw += bonus_of(goals, shots)
    raw -= penalty_of(minutes)
    if raw < 0:
        return 0
    if raw > SCORE_CAP:
        return SCORE_CAP
    return raw


def tier_of(score):
    if score >= 6500:
        return "ELITE"
    if score >= 4500:
        return "STRONG"
    if score >= 3000:
        return "SOLID"
    if score >= 1500:
        return "AVERAGE"
    return "POOR"


def mean_of(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def stats_of(records):
    """Aggregate score statistics over a list of records."""
    values = []
    elite = 0
    goals = 0
    for rec in records:
        score = score_of(rec.goals, rec.assists, rec.minutes, rec.shots)
        values.append(score)
        goals += rec.goals
        if tier_of(score) == "ELITE":
            elite += 1
    total = 0
    for value in values:
        total += value
    peak = 0
    low = 0
    if len(values) > 0:
        peak = max(values)
        low = min(values)
    return {
        "records": len(values),
        "total": total,
        "mean": mean_of(values),
        "median": median_of(values),
        "max": peak,
        "min": low,
        "elite": elite,
        "goals": goals,
    }


def format_stats(athletes, agg):
    parts = [
        "STATS",
        "athletes=" + str(athletes),
        "records=" + str(agg["records"]),
        "total=" + str(agg["total"]),
        "mean=" + str(agg["mean"]),
        "median=" + str(agg["median"]),
        "max=" + str(agg["max"]),
        "min=" + str(agg["min"]),
        "elite=" + str(agg["elite"]),
    ]
    return " ".join(parts)
