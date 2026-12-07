from parser import parse_int, require_id
from store import Stop


def add_stop(store, tokens):
    if len(tokens) != 7:
        raise ValueError("ARGS")
    sid = require_id(tokens[1])
    pos = parse_int(tokens[2], 0, 1000)
    red = parse_int(tokens[3], 0, 255)
    green = parse_int(tokens[4], 0, 255)
    blue = parse_int(tokens[5], 0, 255)
    alpha = parse_int(tokens[6], 0, 255)
    if store.find(sid) >= 0:
        return "ERR DUP"
    if not store.add(Stop(sid, pos, red, green, blue, alpha)):
        return "ERR FULL"
    return "OK ADD " + sid


def set_stop(store, tokens):
    if len(tokens) != 4:
        raise ValueError("ARGS")
    sid = require_id(tokens[1])
    field = tokens[2]
    if field not in ("p", "r", "g", "b", "a"):
        return "ERR FIELD"
    high = 1000 if field == "p" else 255
    value = parse_int(tokens[3], 0, high)
    index = store.find(sid)
    if index < 0:
        return "ERR NOTFOUND"
    store.items[index].set_field(field, value)
    return "OK SET %s %s %d" % (sid, field, value)


def delete_stop(store, tokens):
    if len(tokens) != 2:
        raise ValueError("ARGS")
    sid = require_id(tokens[1])
    if not store.remove(sid):
        return "ERR NOTFOUND"
    return "OK DEL " + sid


def apply_mutation(store, tokens):
    command = tokens[0]
    if command == "ADD":
        return add_stop(store, tokens)
    if command == "SET":
        return set_stop(store, tokens)
    return delete_stop(store, tokens)
