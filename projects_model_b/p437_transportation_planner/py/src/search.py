"""Predicate filtering, multi-key sorting and top-K leaderboards."""

from domain import efficiency
from metrics import route_line


def matches(route, values):
    """Evaluate the optional FILTER predicates with short-circuit guards."""
    if "mode" in values and route.mode != values["mode"]:
        return False
    if "maxcost" in values and route.cost_cents > values["maxcost"]:
        return False
    if "mindist" in values and route.dist_m < values["mindist"]:
        return False
    if "minscore" in values and efficiency(route) < values["minscore"]:
        return False
    return True


def sort_key(route, mode):
    """Deterministic multi-key ordering; numeric keys descend, id ascends."""
    score = efficiency(route)
    if mode == "id":
        return (route.rid,)
    if mode == "dist":
        return (-route.dist_m, -score, route.dur_min, route.rid)
    if mode == "dur":
        return (route.dur_min, -score, -route.dist_m, route.rid)
    if mode == "cost":
        return (route.cost_cents, -score, -route.dist_m, route.rid)
    return (-score, -route.dist_m, route.dur_min, route.rid)


def apply_filter(registry, values):
    """Return the FILTER header plus canonical route rows."""
    order = values.get("sort", "score")
    selected = [route for route in registry.ordered() if matches(route, values)]
    selected.sort(key=lambda route: sort_key(route, order))
    if "k" in values:
        selected = selected[: values["k"]]
    lines = ["FILTER count=%d" % len(selected)]
    for route in selected:
        lines.append(route_line(route))
    return lines


def apply_rank(registry, values):
    """Return the RANK header plus the best k routes by efficiency."""
    pool = registry.ordered()
    if "mode" in values:
        pool = [route for route in pool if route.mode == values["mode"]]
    pool.sort(key=lambda route: sort_key(route, "score"))
    limit = values.get("k", 5)
    pool = pool[:limit]
    lines = ["RANK count=%d" % len(pool)]
    for index, route in enumerate(pool):
        lines.append(
            "RANKED rank=%d id=%s mode=%s score=%d"
            % (index + 1, route.rid, route.mode, efficiency(route))
        )
    return lines
