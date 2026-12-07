"""Predicate filtering, deterministic sorting, and shortest-path search."""
from domain import MODE_SET
from lexer import parse_uint

SORT_FIELDS = ("id", "minutes", "km", "cost", "safety", "mode")


def _route_key(route, field):
    if field == "id":
        return (route.rid,)
    if field == "mode":
        return (route.mode, route.rid)
    return (getattr(route, field), route.rid)


def filter_routes(routes, query):
    """Apply range predicates, sort, and take the requested top-K window."""
    mode = query.get("mode")
    if mode is not None:
        mode = mode.upper()
        if mode == "":
            return 0, [], "ERR ARG"
        if mode not in MODE_SET:
            return 0, [], "ERR MODE"
    max_minutes = None
    if "max_minutes" in query:
        max_minutes = parse_uint(query["max_minutes"], 0, 1440)
        if max_minutes is None:
            return 0, [], "ERR BOUNDS"
    min_safety = None
    if "min_safety" in query:
        min_safety = parse_uint(query["min_safety"], 0, 100)
        if min_safety is None:
            return 0, [], "ERR BOUNDS"
    sort_field = query.get("sort", "id").lower()
    if sort_field not in SORT_FIELDS:
        return 0, [], "ERR FIELD"
    limit = None
    if "limit" in query:
        limit = parse_uint(query["limit"], 1, 100)
        if limit is None:
            return 0, [], "ERR BOUNDS"

    matches = []
    for route in routes.values():
        if mode is not None and route.mode != mode:
            continue
        if max_minutes is not None and route.minutes > max_minutes:
            continue
        if min_safety is not None and route.safety < min_safety:
            continue
        matches.append(route)
    matches.sort(key=lambda item: _route_key(item, sort_field))
    shown = matches if limit is None else matches[:limit]
    return len(matches), shown, None


def plan_path(routes, src, dst, mode=None):
    """Bellman-Ford over (minutes, hops, route-id sequence) labels."""
    nodes = set()
    for route in routes.values():
        nodes.add(route.src)
        nodes.add(route.dst)
    if src not in nodes or dst not in nodes:
        return [], "ERR NO_ROUTE"
    best = {src: (0, 0, ())}
    ordered = [routes[rid] for rid in sorted(routes)]
    for _ in range(max(0, len(nodes) - 1)):
        changed = False
        for route in ordered:
            if mode is not None and route.mode != mode:
                continue
            base = best.get(route.src)
            if base is None:
                continue
            candidate = (
                base[0] + route.minutes,
                base[1] + 1,
                base[2] + (route.rid,),
            )
            current = best.get(route.dst)
            if current is None or candidate < current:
                best[route.dst] = candidate
                changed = True
        if not changed:
            break
    label = best.get(dst)
    if label is None or label[0] <= 0:
        return [], "ERR NO_ROUTE"
    legs = []
    for rid in label[2]:
        route = routes[rid]
        legs.append(route)
    return legs, None
