"""Integer-only scoring, alerting and statistical output helpers."""
from domain import MAX_RESOURCES


def score_of(challenge):
    """Feasibility score using non-negative floor division only."""
    need = challenge.players * 50
    if challenge.resources >= need:
        fit = 50
    else:
        fit = (challenge.resources * 50) // need
    balance = 40 - abs(challenge.players - 4) * 10
    mission = min(challenge.targets(), 300)
    return 100 + balance + challenge.difficulty * 25 + mission + fit


def tier_of(score):
    """Map a numeric score onto a fixed qualitative tier."""
    if score >= 480:
        return "ELITE"
    if score >= 380:
        return "STRONG"
    if score >= 280:
        return "BALANCED"
    if score >= 180:
        return "FRAGILE"
    return "BROKEN"


def alerts_of(challenge):
    """Fixed-order policy alerts, or NONE when all rules are quiet."""
    need = challenge.players * 50
    alerts = []
    if challenge.players == 6 and challenge.resources < 300:
        alerts.append("OVERCROWDED")
    if challenge.difficulty == 5 and challenge.players <= 2:
        alerts.append("BRUTAL")
    if challenge.resources < need and challenge.mission_count() >= 3:
        alerts.append("STARVED")
    if challenge.difficulty <= 1 and challenge.targets() < 20:
        alerts.append("TRIVIAL")
    return ",".join(alerts) if alerts else "NONE"


def mean_of(values):
    """Floor mean over a non-empty integer sample."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Floor median; even samples average the two middle integers."""
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_of(values, percent):
    """Nearest-rank-below index computed with integer arithmetic."""
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    if index < 0:
        index = 0
    return ordered[index]


def render_row(challenge, score):
    """One canonical FILTER row."""
    return ("ROW id=%s board=%s players=%d difficulty=%d resources=%d "
            "missions=%d targets=%d score=%d tier=%s" %
            (challenge.cid, challenge.board, challenge.players,
             challenge.difficulty, challenge.resources,
             challenge.mission_count(), challenge.targets(),
             score, tier_of(score)))


def render_summary(scores):
    """Aggregate footer used by the leaderboard."""
    if not scores:
        return "SUMMARY mean=0 median=0 max=0 p90=0"
    top = max(scores)
    return "SUMMARY mean=%d median=%d max=%d p90=%d" % (
        mean_of(scores), median_of(scores), top, percentile_of(scores, 90))
