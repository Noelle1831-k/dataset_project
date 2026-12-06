"""State transitions: create/update/delete with validation and undo capture."""

from parser import (
    MAX_DIST,
    MAX_FARE,
    MAX_MINUTES,
    int_in_range,
    parse_int,
    valid_id,
)


def parse_route_numbers(minutes_token, fare_token, dist_token):
    """Validate three non-negative integer fields in protocol order."""
    minutes = parse_int(minutes_token)
    if minutes is None:
        return None, "BAD_INT"
    fare = parse_int(fare_token)
    if fare is None:
        return None, "BAD_INT"
    dist = parse_int(dist_token)
    if dist is None:
        return None, "BAD_INT"
    if not int_in_range(minutes, 1, MAX_MINUTES):
        return None, "RANGE"
    if not int_in_range(fare, 0, MAX_FARE):
        return None, "RANGE"
    if not int_in_range(dist, 0, MAX_DIST):
        return None, "RANGE"
    return {"minutes": minutes, "fare": fare, "dist": dist}, None


def stop_add(store, history, args):
    """Create one stop; returns an error code or None on success."""
    if len(args) != 2:
        return "ARG_COUNT"
    stop_id = args[0]
    if not valid_id(stop_id):
        return "BAD_ID"
    zone = parse_int(args[1])
    if zone is None:
        return "BAD_INT"
    if not int_in_range(zone, 1, 99):
        return "RANGE"
    if store.has_stop(stop_id):
        return "DUP_STOP"
    if store.add_stop(stop_id, zone) is False:
        return "CAPACITY"
    history.record("STOP_ADD", {"id": stop_id})
    return None


def route_add(store, history, args):
    """Create a directed route between two existing, distinct stops."""
    if len(args) != 6:
        return "ARG_COUNT"
    route_id = args[0]
    src = args[1]
    dst = args[2]
    for token in (route_id, src, dst):
        if not valid_id(token):
            return "BAD_ID"
    numbers, code = parse_route_numbers(args[3], args[4], args[5])
    if code is not None:
        return code
    if not store.has_stop(src) or not store.has_stop(dst):
        return "NO_STOP"
    if src == dst:
        return "SELF_LOOP"
    if store.has_route(route_id):
        return "DUP_ROUTE"
    route = {"id": route_id, "from": src, "to": dst}
    route.update(numbers)
    if store.add_route(route) is False:
        return "CAPACITY"
    history.record("ROUTE_ADD", {"id": route_id})
    return None


def route_upd(store, history, args):
    """Update the three numeric fields of an existing route."""
    if len(args) != 4:
        return "ARG_COUNT"
    route_id = args[0]
    if not valid_id(route_id):
        return "BAD_ID"
    numbers, code = parse_route_numbers(args[1], args[2], args[3])
    if code is not None:
        return code
    old_route = store.get_route(route_id)
    if old_route is None:
        return "NO_ROUTE"
    updated = dict(old_route)
    updated.update(numbers)
    store.add_route(updated)
    history.record("ROUTE_UPD", {"route": dict(old_route)})
    return None


def route_del(store, history, args):
    """Delete an existing route, recording its full value for undo."""
    if len(args) != 1:
        return "ARG_COUNT"
    route_id = args[0]
    if not valid_id(route_id):
        return "BAD_ID"
    old_route = store.get_route(route_id)
    if old_route is None:
        return "NO_ROUTE"
    store.remove_route(route_id)
    history.record("ROUTE_DEL", {"route": dict(old_route)})
    return None
