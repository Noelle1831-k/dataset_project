"""Filtering and deterministic shortest-path queries."""

from parser import valid_city, parse_modes


def list_routes(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    origin = tokens[1]
    dest = tokens[2]
    if not valid_city(origin) or not valid_city(dest):
        return ["ERR ARG"]
    matches = []
    for route in store.sorted_routes():
        if route.origin == origin and route.dest == dest:
            matches.append(route)
    lines = ["LIST %d" % len(matches)]
    for route in matches:
        lines.append("R %d %s %s %d %d %d %d" % (
            route.rid, route.origin, route.dest, route.distance,
            route.minutes, route.cost, route.traffic))
    return lines


def edge_weight(route, mode):
    if mode == "short":
        return route.minutes * (100 + route.traffic)
    if mode == "cheap":
        return route.cost * 100 + route.minutes
    return route.traffic * 100 + route.minutes


def better(candidate, current):
    if current is None:
        return True
    if candidate[0] != current[0]:
        return candidate[0] < current[0]
    if len(candidate[3]) != len(current[3]):
        return len(candidate[3]) < len(current[3])
    return candidate[3] < current[3]


def plan_trip(store, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    origin = tokens[1]
    dest = tokens[2]
    mode = tokens[3]
    if not valid_city(origin) or not valid_city(dest) or not parse_modes(mode):
        return ["ERR ARG"]
    if origin == dest:
        return ["ERR SAME_CITY"]
    routes = store.sorted_routes()
    state = {origin: (0, 0, 0, [])}
    passes = max(1, store.city_count())
    for _ in range(passes):
        changed = False
        for route in routes:
            base = state.get(route.origin)
            if base is None:
                continue
            weight = base[0] + edge_weight(route, mode)
            candidate = (weight, base[1] + route.minutes,
                         base[2] + route.cost, base[3] + [route.rid])
            if better(candidate, state.get(route.dest)):
                state[route.dest] = candidate
                changed = True
        if not changed:
            break
    final = state.get(dest)
    if final is None:
        return ["ERR NO_PATH"]
    ids = ",".join(str(value) for value in final[3])
    return ["PLAN %d %d %d %d %s" % (
        final[0], final[1], final[2], len(final[3]), ids)]
