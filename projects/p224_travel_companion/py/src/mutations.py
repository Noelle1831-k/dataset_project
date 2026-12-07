"""Create, update and delete transitions with invariant checks."""

from parser import ParseError, parse_int, parse_mode, parse_name
from store import MAX_ROUTES

START_MIN = 0
DIST_MAX_DIST = 100000
COST_MAX_COST = 1000000
END_MAX = 1440
DIST_MIN = 1
COST_MIN = 0


def build_leg(rid, name, mode, start, end, dist, cost):
    if end <= start:
        raise ParseError("ARG")
    return {
        "id": rid,
        "name": name,
        "mode": mode,
        "start": start,
        "end": end,
        "dist": dist,
        "cost": cost,
        "seq": None,
    }


def add_leg(store, rid, name, mode, start, end, dist, cost):
    if store.has(rid):
        raise ParseError("DUP")
    if store.count() >= MAX_ROUTES:
        raise ParseError("CAP")
    leg = build_leg(rid, name, mode, start, end, dist, cost)
    store.insert(leg)
    store.record({"kind": "add", "id": rid})
    return ["OK ADDED %s %d" % (rid, store.count())]


def _field_value(field, token):
    if field == "name":
        return parse_name(token)
    if field == "mode":
        return parse_mode(token)
    if field == "start":
        return parse_int(token, START_MIN, END_MAX)
    if field == "end":
        return parse_int(token, START_MIN, END_MAX)
    if field == "dist":
        return parse_int(token, DIST_MIN, DIST_MAX_DIST)
    return parse_int(token, COST_MIN, COST_MAX_COST)


def update_leg(store, rid, field, token):
    leg = store.need(rid)
    value = _field_value(field, token)
    probe = dict(leg)
    probe[field] = value
    if probe["end"] <= probe["start"]:
        raise ParseError("ARG")
    old = leg[field]
    leg[field] = value
    store.record({"kind": "update", "id": rid, "field": field, "old": old})
    return ["OK UPDATED %s %s %d" % (rid, field, store.count())]


def delete_leg(store, rid):
    leg = store.need(rid)
    store.remove(rid)
    store.record({"kind": "del", "id": rid, "leg": dict(leg)})
    return ["OK DELETED %s %d" % (rid, store.count())]


