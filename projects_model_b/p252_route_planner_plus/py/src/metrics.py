"""Integer statistical rollups and canonical report formatting."""

import domain


def summarize(routes):
    """Compute count, minute distribution, cost and mode rollups."""
    if not routes:
        return {"count": 0, "minutes_total": 0, "minutes_mean": 0,
                "minutes_median": 0, "minutes_p95": 0, "cost_total": 0,
                "score_min": 0, "score_max": 0, "by_mode": []}
    minutes = [domain.travel_minutes(route) for route in routes]
    minutes.sort()
    scores = [domain.route_score(route) for route in routes]
    total = 0
    for value in minutes:
        total += value
    by_mode = []
    for mode in domain.MODE_ORDER:
        group = [route for route in routes if route.mode == mode]
        if not group:
            continue
        group_minutes = 0
        group_cost = 0
        for route in group:
            group_minutes += domain.travel_minutes(route)
            group_cost += route.cost
        by_mode.append((mode, len(group), group_minutes, group_cost))
    count = len(minutes)
    return {"count": count, "minutes_total": total,
            "minutes_mean": total // count,
            "minutes_median": minutes[(count - 1) // 2],
            "minutes_p95": minutes[(95 * (count - 1)) // 100],
            "cost_total": sum(route.cost for route in routes),
            "score_min": min(scores), "score_max": max(scores),
            "by_mode": by_mode}


def render_report(routes):
    """Format the summary as a header plus one line per present mode."""
    stats = summarize(routes)
    header = ("REPORT count=%d minutes_total=%d minutes_mean=%d minutes_median=%d "
              "minutes_p95=%d cost_total=%d score_min=%d score_max=%d") % (
                  stats["count"], stats["minutes_total"], stats["minutes_mean"],
                  stats["minutes_median"], stats["minutes_p95"],
                  stats["cost_total"], stats["score_min"], stats["score_max"])
    lines = [header]
    for mode, count, minutes, cost in stats["by_mode"]:
        lines.append("MODE %s count=%d minutes=%d cost=%d" % (mode, count, minutes, cost))
    return "\n".join(lines)
