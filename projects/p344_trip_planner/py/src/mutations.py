"""State-changing route commands and their validation guards."""

from parser import LIMITS, FIELDS, parse_int, parse_range, route_args, ID_LO, ID_HI
from store import Route


def add_route(store, history, tokens):
    args = route_args(tokens)
    if args is None:
        return ["ERR ARG"]
    rid, origin, dest, distance, minutes, cost, traffic = args
    if store.get(rid) is not None:
        return ["ERR DUP_ID"]
    if not store.has_capacity():
        return ["ERR FULL"]
    route = Route(rid, origin, dest, distance, minutes, cost, traffic)
    store.insert(route)
    history.record("ADD", None, route.copy())
    return ["OK ADD %d" % rid]


def update_route(store, history, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    rid = parse_range(tokens[1], ID_LO, ID_HI)
    if rid is None:
        return ["ERR ARG"]
    field = tokens[2]
    if field not in FIELDS:
        return ["ERR FIELD"]
    low, high = LIMITS[field]
    value = parse_range(tokens[3], low, high)
    if value is None:
        return ["ERR RANGE"]
    route = store.get(rid)
    if route is None:
        return ["ERR NOT_FOUND"]
    before = route.copy()
    route.set_field(field, value)
    history.record("UPDATE", before, route.copy())
    return ["OK UPDATE %d" % rid]


def delete_route(store, history, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    rid = parse_range(tokens[1], ID_LO, ID_HI)
    if rid is None:
        return ["ERR ARG"]
    route = store.get(rid)
    if route is None:
        return ["ERR NOT_FOUND"]
    before = route.copy()
    store.remove(rid)
    history.record("DEL", before, None)
    return ["OK DEL %d" % rid]
