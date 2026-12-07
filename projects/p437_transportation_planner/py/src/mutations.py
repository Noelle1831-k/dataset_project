"""State transitions for the route registry with invariant and history checks."""

import parser
import store as model


def range_error(status):
    if status == 1:
        return "ERR ARG"
    return "ERR RANGE"


def normalize_nodes(src, dst):
    return (src.upper(), dst.upper())


def add_route(state, history, args):
    if len(args) != 7:
        return "ERR ARG"
    rid = args[0]
    mode = parser.parse_mode(args[1])
    src, dst = normalize_nodes(args[2], args[3])
    if not parser.is_ident(rid) or not parser.is_code(src) or not parser.is_code(dst):
        return "ERR ARG"
    if src == dst:
        return "ERR ARG"
    if mode is None:
        return "ERR MODE"
    dist, s1 = parser.parse_bounded(args[4], model.MIN_DIST, model.MAX_DIST)
    dur, s2 = parser.parse_bounded(args[5], model.MIN_DUR, model.MAX_DUR)
    cost, s3 = parser.parse_bounded(args[6], model.MIN_COST, model.MAX_COST)
    if s1 == 1 or s2 == 1 or s3 == 1:
        return "ERR ARG"
    if s1 == 2 or s2 == 2 or s3 == 2:
        return "ERR RANGE"
    if state.has(rid):
        return "ERR DUP"
    route = model.Route(rid, mode, src, dst, dist, dur, cost, state.next_stamp())
    state.put(route)
    history.push({"kind": "ADD", "rid": rid, "route": None, "prev": None})
    return "OK ADD " + rid


def update_route(state, history, args):
    if len(args) != 4:
        return "ERR ARG"
    rid = args[0]
    if not parser.is_ident(rid):
        return "ERR ARG"
    dist, s1 = parser.parse_bounded(args[1], model.MIN_DIST, model.MAX_DIST)
    dur, s2 = parser.parse_bounded(args[2], model.MIN_DUR, model.MAX_DUR)
    cost, s3 = parser.parse_bounded(args[3], model.MIN_COST, model.MAX_COST)
    if s1 == 1 or s2 == 1 or s3 == 1:
        return "ERR ARG"
    if s1 == 2 or s2 == 2 or s3 == 2:
        return "ERR RANGE"
    route = state.get(rid)
    if route is None:
        return "ERR NOENT"
    history.push({"kind": "UPD", "rid": rid, "route": None,
                  "prev": (route.dist, route.dur, route.cost)})
    route.apply_metrics(dist, dur, cost)
    state.invalidate()
    return "OK UPD " + rid + " " + str(dist) + " " + str(dur) + " " + str(cost)


def delete_route(state, history, args):
    if len(args) != 1:
        return "ERR ARG"
    rid = args[0]
    if not parser.is_ident(rid):
        return "ERR ARG"
    route = state.get(rid)
    if route is None:
        return "ERR NOENT"
    history.push({"kind": "DEL", "rid": rid, "route": route.clone(), "prev": None})
    state.drop(rid)
    return "OK DEL " + rid
