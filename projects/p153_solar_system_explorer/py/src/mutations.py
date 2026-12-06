"""State transitions for ADD, UPDATE and DEL with ordering guards."""

from parser import (valid_id, valid_name, valid_kind, valid_field,
                    is_int_token, parse_int, INT_LIMIT)
from store import Body
from history import record_add, record_update, record_del

MAX_CHAIN = 10000
NUMERIC_FIELDS = ("orbit_days", "radius_km", "distance_km", "discovered")


def _int_arg(tok):
    if not is_int_token(tok):
        return None
    return parse_int(tok)


def _parent_guard(store, bid, parent):
    if parent == "-":
        return ""
    if not valid_id(parent):
        return "ERR BAD_PARENT"
    if not store.has(parent):
        return "ERR NOT_FOUND"
    cursor = parent
    steps = 0
    while cursor != "-" and steps < MAX_CHAIN:
        if cursor == bid:
            return "ERR CYCLE"
        current = store.get(cursor)
        if current is None:
            break
        cursor = current.parent
        steps += 1
    return ""


def add(store, hist, args):
    if len(args) != 8:
        return ["ERR SYNTAX"]
    bid, name, kind, parent = args[0], args[1], args[2], args[3]
    if not valid_id(bid):
        return ["ERR BAD_ID"]
    if not valid_name(name):
        return ["ERR BAD_NAME"]
    if not valid_kind(kind):
        return ["ERR BAD_KIND"]
    if parent != "-" and not valid_id(parent):
        return ["ERR BAD_PARENT"]
    numbers = []
    for tok in args[4:]:
        value = _int_arg(tok)
        if value is None:
            return ["ERR BAD_VALUE"]
        numbers.append(value)
    orbit, radius, distance, discovered = numbers
    if orbit < 1 or radius < 1 or distance < 0:
        return ["ERR BAD_VALUE"]
    if store.has(bid):
        return ["ERR DUP_ID"]
    err = _parent_guard(store, bid, parent)
    if err:
        return [err]
    body = Body(bid, name, kind, parent, orbit, radius, distance, discovered)
    store.insert(body)
    record_add(hist, body)
    return ["OK ADD " + bid]


def update(store, hist, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    bid, field, raw = args[0], args[1], args[2]
    if not valid_id(bid):
        return ["ERR BAD_ID"]
    if not valid_field(field):
        return ["ERR BAD_FIELD"]
    body = store.get(bid)
    if body is None:
        return ["ERR NOT_FOUND"]
    if field == "name":
        if not valid_name(raw):
            return ["ERR BAD_NAME"]
        old = body.name
        body.set_field(field, raw)
        record_update(hist, body, field, old)
        return ["OK UPDATE %s name %s" % (bid, raw)]
    if field == "kind":
        if not valid_kind(raw):
            return ["ERR BAD_KIND"]
        old = body.kind
        body.set_field(field, raw)
        record_update(hist, body, field, old)
        return ["OK UPDATE %s kind %s" % (bid, raw)]
    if field == "parent":
        old = body.parent
        err = _parent_guard(store, bid, raw)
        if err:
            return [err]
        body.set_field(field, raw)
        record_update(hist, body, field, old)
        return ["OK UPDATE %s parent %s" % (bid, raw)]
    value = _int_arg(raw)
    if value is None:
        return ["ERR BAD_VALUE"]
    if field == "orbit_days" and value < 1:
        return ["ERR BAD_VALUE"]
    if field == "radius_km" and value < 1:
        return ["ERR BAD_VALUE"]
    if field == "distance_km" and value < 0:
        return ["ERR BAD_VALUE"]
    if value < -INT_LIMIT or value > INT_LIMIT:
        return ["ERR BAD_VALUE"]
    old = body.raw_field(field)
    body.set_field(field, value)
    record_update(hist, body, field, old)
    return ["OK UPDATE %s %s %d" % (bid, field, value)]


def delete(store, hist, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    bid = args[0]
    if not valid_id(bid):
        return ["ERR BAD_ID"]
    body = store.get(bid)
    if body is None:
        return ["ERR NOT_FOUND"]
    if store.has_children(bid):
        return ["ERR HAS_CHILDREN"]
    record_del(hist, body)
    store.remove(bid)
    return ["OK DEL " + bid]
