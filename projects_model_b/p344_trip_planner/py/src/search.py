"""Predicate filtering, multi-key ordering and trip-plan ranking."""
from domain import MODES
from lexer import is_identifier, parse_int
from metrics import render_plan, render_route

SORTS = ("score", "time", "cost", "distance", "id")


def parse_query(tokens):
    """Decode FILTER key=value operands into a normalized query."""
    query = {"sort": "score", "limit": 5}
    seen = set()
    for token in tokens:
        if "=" not in token:
            return None
        key, raw = token.split("=", 1)
        if key in seen:
            return None
        seen.add(key)
        if key in ("origin", "destination"):
            if not is_identifier(raw):
                return None
            query[key] = raw
        elif key == "mode":
            if raw not in MODES:
                return None
            query[key] = raw
        elif key in ("max_cost", "max_time", "min_distance"):
            bounds = (0, 10000000) if key == "max_cost" else (1, 100000)
            value = parse_int(raw, *bounds)
            if value is None:
                return None
            query[key] = value
        elif key == "sort":
            if raw not in SORTS:
                return None
            query[key] = raw
        elif key == "limit":
            value = parse_int(raw, 1, 50)
            if value is None:
                return None
            query[key] = value
        else:
            return None
    return query


def _matches(route, query):
    if "origin" in query and route.origin != query["origin"]:
        return False
    if "destination" in query and route.destination != query["destination"]:
        return False
    if "mode" in query and route.mode != query["mode"]:
        return False
    if "max_cost" in query and route.cost > query["max_cost"]:
        return False
    if "max_time" in query and route.duration > query["max_time"]:
        return False
    if "min_distance" in query and route.distance < query["min_distance"]:
        return False
    return True


def _order(route, key):
    if key == "score":
        return (-route.score(), route.duration, route.cost, route.route_id)
    if key == "time":
        return (route.duration, route.cost, route.route_id)
    if key == "cost":
        return (route.cost, route.duration, route.route_id)
    if key == "distance":
        return (route.distance, route.route_id)
    return (route.route_id,)


def filter_routes(registry, tokens):
    """Execute a FILTER command and return output lines."""
    query = parse_query(tokens)
    if query is None:
        return ["ERR BAD_ARG"]
    routes = [r for r in registry.values() if _matches(r, query)]
    routes.sort(key=lambda r: _order(r, query["sort"]))
    return [render_route(r) for r in routes[:query["limit"]]] or ["NONE"]


def plan_trip(registry, tokens):
    """Rank feasible direct routes for a trip request."""
    if len(tokens) not in (4, 5):
        return ["ERR SYNTAX"]
    origin, destination = tokens[0], tokens[1]
    budget = parse_int(tokens[2], 0, 10000000)
    limit = parse_int(tokens[4], 1, 10) if len(tokens) == 5 else 3
    if not is_identifier(origin) or not is_identifier(destination):
        return ["ERR BAD_ARG"]
    if budget is None or parse_int(tokens[3], 1, 100000) is None or limit is None:
        return ["ERR BAD_ARG"]
    max_minutes = parse_int(tokens[3], 1, 100000)
    routes = [r for r in registry.values()
              if r.origin == origin and r.destination == destination
              and r.cost <= budget and r.duration <= max_minutes]
    routes.sort(key=lambda r: (-r.score(), r.duration, r.cost, r.route_id))
    return [render_plan(i + 1, r) for i, r in enumerate(routes[:limit])] or ["NONE"]
