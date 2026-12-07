"""Validated create, update, and delete state transitions."""

from parser import (LIMITS, field_name, mode_code, parse_bounded,
                    parse_route_args, valid_token)
from ranking import compute_score


def add_route(store, history, args):
    record, error = parse_route_args(args)
    if record is None:
        return (False, "ERR " + error)
    rid = record["id"]
    if store.has(rid):
        return (False, "ERR DUP")
    history.remember("ADD " + rid, store)
    store.put(record)
    return (True, "OK ADD " + rid + " " + str(compute_score(record)))


def update_route(store, history, args):
    if len(args) != 3:
        return (False, "ERR SYNTAX")
    rid, raw_field, value = args
    if not valid_token(rid):
        return (False, "ERR ARG")
    route = store.get(rid)
    if route is None:
        return (False, "ERR NOTFOUND")
    field = field_name(raw_field)
    if not field:
        return (False, "ERR ARG")
    if field == "MODE":
        code = mode_code(value)
        if code < 0:
            return (False, "ERR MODE")
        normalized = value.upper()
    elif field in ("ORIGIN", "DEST"):
        if not valid_token(value):
            return (False, "ERR ARG")
        normalized = value
    else:
        ok, parsed, error = parse_bounded(value, *LIMITS[field])
        if not ok:
            return (False, "ERR " + error)
        normalized = parsed
    old_score = compute_score(route)
    history.remember("UPD " + rid, store)
    if field == "MODE":
        route["mode"] = normalized
    elif field == "ORIGIN":
        route["origin"] = normalized
    elif field == "DEST":
        route["dest"] = normalized
    elif field == "DIST":
        route["dist"] = normalized
    elif field == "MINUTES":
        route["minutes"] = normalized
    elif field == "COST":
        route["cost"] = normalized
    else:
        route["traffic"] = normalized
    new_score = compute_score(route)
    return (True, "OK UPD " + rid + " " + str(old_score) + " " + str(new_score))


def delete_route(store, history, args):
    if len(args) != 1:
        return (False, "ERR SYNTAX")
    rid = args[0]
    if not valid_token(rid):
        return (False, "ERR ARG")
    if not store.has(rid):
        return (False, "ERR NOTFOUND")
    history.remember("DEL " + rid, store)
    store.remove(rid)
    return (True, "OK DEL " + rid)
