"""Predicate filtering, deterministic ranking and plan rendering."""

import domain


def select_routes(routes, budget, mode, maxdistance, maxtraffic, limit):
    """Filter eligible routes and rank by score then identifier."""
    eligible = []
    for route in routes:
        if route.cost > budget:
            continue
        if mode is not None and route.mode != mode:
            continue
        if route.distance > maxdistance:
            continue
        if route.traffic > maxtraffic:
            continue
        eligible.append(route)
    ranked = sorted(eligible, key=lambda route: (domain.route_score(route), route.rid))
    return len(eligible), ranked[:limit]


def render_plan(eligible_count, chosen, budget, score_fn, render_fn):
    """Render a compact plan header followed by ranked route lines."""
    lines = ["PLAN eligible=%d shown=%d budget=%d" % (eligible_count, len(chosen), budget)]
    for index, route in enumerate(chosen, 1):
        lines.append(render_fn(route, index))
    return "\n".join(lines)
