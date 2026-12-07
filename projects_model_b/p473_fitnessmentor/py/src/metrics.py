"""Integer statistical rollups and canonical output formatters."""


def median_effort(profile):
    """Return the lower median effort from the cumulative histogram."""
    if profile.sessions == 0:
        return 0
    target = (profile.sessions - 1) // 2
    seen = 0
    for effort in range(1, 6):
        seen += profile.effort_hist[effort]
        if seen > target:
            return effort
    return 0


def leading_muscle(profile):
    """Return the highest-point muscle, with an alphabetical tie-break."""
    best = "none"
    best_value = -1
    for muscle in ("cardio", "core", "full", "lower", "upper"):
        value = profile.muscle_points[muscle]
        if value > best_value:
            best = muscle
            best_value = value
    return best if best_value > 0 else "none"


def report_lines(profile):
    """Build deterministic aggregate lines for one profile report."""
    if profile.sessions == 0:
        average = 0
    else:
        average = profile.total_effort * 10 // profile.sessions
    line = ("REPORT user={} sessions={} points={} minutes={} reps={} "
            "avg_effort_x10={} median_effort={} top_muscle={}").format(
                profile.user, profile.sessions, profile.points,
                profile.total_minutes, profile.total_reps, average,
                median_effort(profile), leading_muscle(profile))
    return [line]


def leaderboard_lines(metric, rows):
    """Render a ranked top-K result with fixed integer values."""
    lines = ["LEADERBOARD metric={} count={}".format(metric, len(rows))]
    for position, profile, value in rows:
        lines.append("RANK pos={} user={} value={}".format(
            position, profile.user, value))
    return lines
