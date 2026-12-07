"""Predicate filtering, scan helpers and multi-key leaderboard sorting."""
from metrics import health_score, metric_value


def in_age_range(member, minimum, maximum):
    """Check an inclusive age interval."""
    return member.age >= minimum and member.age <= maximum


def filter_members(members, role=None, minimum=None, maximum=None):
    """Filter members by optional role and inclusive age bounds."""
    selected = []
    for member in members:
        if role is not None and member.role != role:
            continue
        if minimum is not None and member.age < minimum:
            continue
        if maximum is not None and member.age > maximum:
            continue
        selected.append(member)
    return selected


def sort_key(member, metric):
    """Build a stable multi-key ordering for the requested metric."""
    value = metric_value(member, metric)
    if metric in ("score", "steps", "logs"):
        return (-value, member.id)
    return (value, member.id)


def leaderboard(members, metric, top):
    """Return the top K ranked members with id-based tie breaking."""
    ranked = sorted(members, key=lambda member: sort_key(member, metric))
    return ranked[:top]


def next_appointment(repository, member_id):
    """Find the earliest scheduled day for a member, or None."""
    rows = repository.appointments_for(member_id)
    if not rows:
        return None
    return rows[0].day


def stronger_than(member, threshold):
    """Short-circuit predicate used for low-score scan summaries."""
    return health_score(member) >= threshold and member.logs > 0
