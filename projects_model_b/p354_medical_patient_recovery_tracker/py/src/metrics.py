"""Statistical rollups, recovery bands and canonical output formatters."""


def mean(values):
    """Non-negative integer floor mean; zero for an empty sample."""
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def median(values):
    """Integer median: middle element, or floored midpoint of the pair."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def band(score):
    """Map a 0..1000 recovery score onto a clinical review band."""
    if score >= 800:
        return "strong"
    if score >= 500:
        return "steady"
    if score >= 250:
        return "guarded"
    return "critical"


def report_line(patient):
    """Render the single-line patient report."""
    return "REPORT id=%s status=%s plan=%s score=%d adherence_bps=%d milestones=%d last_kind=%s trend=%s band=%s" % (
        patient.pid, patient.status, patient.plan, patient.score(),
        patient.adherence_bps(), len(patient.milestones), patient.last_kind(),
        patient.trend(), band(patient.score()),
    )


def row_line(patient):
    return "ROW id=%s status=%s plan=%s score=%d adherence_bps=%d milestones=%d" % (
        patient.pid, patient.status, patient.plan, patient.score(),
        patient.adherence_bps(), len(patient.milestones),
    )


def filter_block(patients):
    """Header plus body lines for a FILTER response."""
    scores = [patient.score() for patient in patients]
    head = "FILTER count=%d mean=%d median=%d max=%d" % (
        len(patients), mean(scores), median(scores), max(scores) if scores else 0,
    )
    lines = [head]
    for patient in patients:
        lines.append(row_line(patient))
    return lines


def leaderboard_block(ranked):
    """Header plus RANK lines for a LEADERBOARD response."""
    scores = [patient.score() for _, patient in ranked]
    lines = ["LEADERBOARD count=%d mean=%d" % (len(ranked), mean(scores))]
    for position, patient in ranked:
        lines.append("RANK %d %s %d %s" % (position, patient.pid, patient.score(), band(patient.score())))
    return lines
