"""Statistical rollups and canonical textual formatters."""


def percentile(values, percent):
    """Select a nearest-rank percentile over an already sorted list."""
    if not values:
        return 0
    index = (len(values) * percent) // 100
    if index >= len(values):
        index = len(values) - 1
    return values[index]


def median_value(values):
    """Integer median using floor for even-sized populations."""
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def render_stats(registry):
    """Build athlete, metric, leader, and per-sport report lines."""
    athletes = registry.all()
    count = len(athletes)
    total = registry.total_matches()
    lines = ["STATS athletes=%d sports=%d matches=%d" % (
        count, registry.sports_count(), total
    )]
    if count == 0:
        lines.append("METRIC avg_skill_bp=0 median_skill=0 p90_skill=0 outliers=0")
        lines.append("LEADER id=0 matches=0 skill=0")
        return lines
    skills = sorted([athlete.skill for athlete in athletes])
    total_skill = sum(skills)
    average_bp = (total_skill * 100) // count
    median = median_value(skills)
    p90 = percentile(skills, 90)
    outliers = 0
    for value in skills:
        if abs(value - median) >= 3:
            outliers += 1
    lines.append("METRIC avg_skill_bp=%d median_skill=%d p90_skill=%d outliers=%d" % (
        average_bp, median, p90, outliers
    ))
    leader = sorted(athletes, key=lambda a: (-a.matches, -a.skill, a.id))[0]
    lines.append("LEADER id=%d matches=%d skill=%d" % (
        leader.id, leader.matches, leader.skill
    ))
    by_sport = {}
    for athlete in athletes:
        by_sport[athlete.sport] = by_sport.get(athlete.sport, 0) + 1
    for sport in sorted(by_sport):
        lines.append("SPORT %s %d" % (sport, by_sport[sport]))
    return lines
