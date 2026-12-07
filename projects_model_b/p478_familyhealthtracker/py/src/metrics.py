"""Integer health calculations, rollups and stable text formatting."""
from domain import role_name

DESCENDING_METRICS = ("score", "steps", "logs")
ASCENDING_METRICS = ("bmi", "weight")


def bmi_tenths(member):
    """Compute BMI in tenths with non-negative floor division."""
    return (member.weight10 * 10000) // (member.height_cm * member.height_cm)


def health_score(member):
    """Calculate the deterministic 0..100 wellness score."""
    score = 100
    bmi = bmi_tenths(member)
    if bmi >= 300:
        score -= 20
    elif bmi > 249:
        penalty = ((bmi - 249) * 10) // 50
        score -= min(20, penalty)
    elif bmi < 185:
        penalty = ((185 - bmi) * 10) // 50
        score -= min(20, penalty)
    if member.bp_sys is not None:
        if member.bp_sys >= 140:
            score -= 20
        elif member.bp_sys >= 130:
            score -= 10
    if member.bp_dia is not None:
        if member.bp_dia >= 90:
            score -= 20
        elif member.bp_dia >= 80:
            score -= 10
    if member.steps is None:
        score -= 5
    elif member.goal > 0 and member.steps >= member.goal:
        score += 10
    elif member.goal > 0 and member.steps * 2 < member.goal:
        score -= 10
    return max(0, min(100, score))


def metric_value(member, metric):
    """Read a comparable numeric metric from a member."""
    if metric == "score":
        return health_score(member)
    if metric == "bmi":
        return bmi_tenths(member)
    if metric == "steps":
        return -1 if member.steps is None else member.steps
    if metric == "weight":
        return member.weight10
    return member.logs


def format_tenths(value):
    """Render a non-negative integer tenths value as one decimal place."""
    return "%d.%d" % (value // 10, value % 10)


def rank_line(position, member, metric):
    """Render one leaderboard row with its ranking metric."""
    score = health_score(member)
    if metric == "score":
        return "RANK pos=%d id=%s score=%d" % (position, member.id, score)
    return "RANK pos=%d id=%s %s=%s score=%d" % (
        position, member.id, metric, _metric_text(member, metric), score)


def _metric_text(member, metric):
    if metric == "bmi":
        return format_tenths(bmi_tenths(member))
    if metric == "weight":
        return format_tenths(member.weight10)
    return str(metric_value(member, metric))


def member_report(member, appointments, next_day):
    """Render a complete profile report, using -- for unrecorded vitals."""
    bp = "--/--"
    if member.bp_sys is not None and member.bp_dia is not None:
        bp = "%d/%d" % (member.bp_sys, member.bp_dia)
    steps = "--" if member.steps is None else str(member.steps)
    next_text = "--" if next_day is None else str(next_day)
    return ("REPORT id=%s name=%s age=%d role=%s bmi=%s score=%d logs=%d "
            "goal=%d weight=%s height=%d bp=%s steps=%s next_appt=%s appts=%d") % (
        member.id, member.name, member.age, role_name(member.role),
        format_tenths(bmi_tenths(member)), health_score(member), member.logs,
        member.goal, format_tenths(member.weight10), member.height_cm, bp,
        steps, next_text, appointments)


def rollup(members):
    """Return integer mean, median, p90 and low-score outlier count."""
    if not members:
        return 0, 0, 0, 0
    scores = sorted(health_score(member) for member in members)
    total = 0
    for score in scores:
        total += score
    mean = total // len(scores)
    middle = len(scores) // 2
    if len(scores) % 2 == 0:
        median = (scores[middle - 1] + scores[middle]) // 2
    else:
        median = scores[middle]
    p90 = scores[(9 * (len(scores) - 1)) // 10]
    outliers = sum(1 for score in scores if score < 60)
    return mean, median, p90, outliers


def summary_line(members):
    """Render a leaderboard aggregate footer."""
    mean, median, p90, outliers = rollup(members)
    return ("SUMMARY count=%d mean_score=%d median_score=%d "
            "p90_score=%d outliers=%d") % (
        len(members), mean, median, p90, outliers)
