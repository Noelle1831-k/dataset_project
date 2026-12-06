"""Aggregate counters and the integer-only STATS report line."""

from ranking import best_id


def median_points(skills):
    if len(skills) == 0:
        return 0
    values = []
    for skill in skills:
        values.append(skill.total_points)
    values.sort()
    n = len(values)
    return values[(n - 1) // 2]


def stats_line(store):
    n = len(store.skills)
    active = 0
    points = 0
    reps = 0
    for skill in store.skills:
        if skill.status == 0:
            active += 1
        points += skill.total_points
        reps += skill.total_reps
    avg = 0
    if n > 0:
        avg = points // n
    median = median_points(store.skills)
    top = best_id(store)
    return "STATS n=%d active=%d points=%d reps=%d avg=%d median=%d top=%s" % (
        n,
        active,
        points,
        reps,
        avg,
        median,
        top,
    )
