"""Statistical rollups and canonical output formatters."""

from domain import DIRS, dir_name, manhattan


def distance_values(reg):
    """Collect sorted manhattan distances from every arrow to the goal."""
    vals = []
    for arrow in reg.arrows.values():
        vals.append(manhattan(arrow.x, arrow.y, reg.goal[0], reg.goal[1]))
    vals.sort()
    return vals


def compute_metrics(reg):
    """Return count / mean_x100 / median / p90 / outliers / histogram."""
    vals = distance_values(reg)
    total = 0
    hist = [0, 0, 0, 0]
    for arrow in reg.arrows.values():
        total += manhattan(arrow.x, arrow.y, reg.goal[0], reg.goal[1])
        hist[arrow.dir] += 1
    count = len(vals)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0, "hist": hist}
    mean = (total * 100) // count
    if count % 2 == 1:
        median = vals[count // 2]
    else:
        median = (vals[count // 2 - 1] + vals[count // 2]) // 2
    p90 = vals[min(count - 1, (9 * count) // 10)]
    outliers = 0
    for value in vals:
        if value > 2 * median:
            outliers += 1
    return {"count": count, "mean": mean, "median": median, "p90": p90,
            "outliers": outliers, "hist": hist}


def stats_line(reg):
    """Render the STATS reply line from the metric rollup."""
    m = compute_metrics(reg)
    return "STATS arrows=%d mean_x100=%d median=%d p90=%d outliers=%d up=%d right=%d down=%d left=%d" % (
        m["count"], m["mean"], m["median"], m["p90"], m["outliers"],
        m["hist"][0], m["hist"][1], m["hist"][2], m["hist"][3])


def grade_for(score):
    """Map a 0..10000 score onto a letter grade band."""
    if score >= 9500:
        return "A"
    if score >= 8500:
        return "B"
    if score >= 7000:
        return "C"
    if score >= 5000:
        return "D"
    return "E"


def eval_line(reg):
    """Render the EVAL reply line: score, grade, lower bound, efficiency."""
    arrows = reg.arrow_count()
    dist = manhattan(reg.pos[0], reg.pos[1], reg.goal[0], reg.goal[1])
    score = 10000 - 300 * arrows - 50 * reg.ticks - 25 * dist
    if score < 0:
        score = 0
    optimal = manhattan(reg.start[0], reg.start[1], reg.goal[0], reg.goal[1])
    if reg.ticks == 0:
        efficiency = 0
    else:
        efficiency = (optimal * 10000) // reg.ticks
        if efficiency > 10000:
            efficiency = 10000
    return "EVAL arrows=%d ticks=%d dist=%d score=%d grade=%s optimal=%d efficiency=%d" % (
        arrows, reg.ticks, dist, score, grade_for(score), optimal, efficiency)


def state_line(reg):
    """Render the STATE reply line for an active or idle board."""
    if not reg.active:
        return "STATE active=0"
    return "STATE size=%d pos=%d,%d start=%d,%d goal=%d,%d arrows=%d walls=%d ticks=%d steps=%d status=%s" % (
        reg.size, reg.pos[0], reg.pos[1], reg.start[0], reg.start[1],
        reg.goal[0], reg.goal[1], reg.arrow_count(), reg.wall_count(),
        reg.ticks, reg.steps, reg.status)


def direction_names():
    """Expose the canonical direction order for callers that need it."""
    return [dir_name(i) for i in range(len(DIRS))]
