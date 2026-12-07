"""ADD, UPDATE, and DEL command handlers with invariant checks."""

from parser import parse_int, valid_id, valid_line, valid_mode
from store import make_vehicle


def _parse_fields(args):
    capacity = parse_int(args[3], 400)
    xpos = parse_int(args[4], 10000)
    ypos = parse_int(args[5], 10000)
    fare = parse_int(args[6], 50000)
    if capacity is None or capacity < 1:
        return None
    if xpos is None or ypos is None or fare is None:
        return None
    return capacity, xpos, ypos, fare


def add_vehicle(store, history, args):
    if len(args) != 7:
        return "ERR SYNTAX"
    identifier = args[0]
    if not valid_id(identifier):
        return "ERR ID"
    if not valid_mode(args[1]):
        return "ERR MODE"
    if not valid_line(args[2]):
        return "ERR LINE"
    parsed = _parse_fields(args)
    if parsed is None:
        return "ERR ARG"
    if store.contains(identifier):
        return "ERR DUP_ID"
    if store.is_full():
        return "ERR CAPACITY"
    capacity, xpos, ypos, fare = parsed
    vehicle = make_vehicle(identifier, args[1], args[2], capacity, xpos, ypos, fare)
    store.add(vehicle)
    history.record("ADD", vehicle)
    return "OK ADD " + identifier


def _update_parsed(args):
    capacity = parse_int(args[1], 400)
    xpos = parse_int(args[2], 10000)
    ypos = parse_int(args[3], 10000)
    fare = parse_int(args[4], 50000)
    if capacity is None or capacity < 1:
        return None
    if xpos is None or ypos is None or fare is None:
        return None
    return capacity, xpos, ypos, fare


def update_vehicle(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    identifier = args[0]
    if not valid_id(identifier):
        return "ERR ID"
    parsed = _update_parsed(args)
    if parsed is None:
        return "ERR ARG"
    current = store.get(identifier)
    if current is None:
        return "ERR NOT_FOUND"
    previous = dict(current)
    capacity, xpos, ypos, fare = parsed
    current["capacity"] = capacity
    current["x"] = xpos
    current["y"] = ypos
    current["fare"] = fare
    store.replace(current)
    history.record("UPDATE", previous)
    return "OK UPDATE " + identifier


def delete_vehicle(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    identifier = args[0]
    if not valid_id(identifier):
        return "ERR ID"
    removed = store.remove(identifier)
    if removed is None:
        return "ERR NOT_FOUND"
    history.record("DEL", removed)
    return "OK DEL " + identifier
