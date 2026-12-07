"""Create, update and delete transitions with invariant checks."""

from parser import parse_int, parse_date, parse_bounded, field_name
from store import Record
import history


def cmd_add(state, args):
    if len(args) != 6:
        return "ERR ARG"
    ident = parse_bounded(args[0], 1, 1000000000)
    date = parse_date(args[1])
    steps = parse_bounded(args[2], 0, 100000)
    sleep = parse_bounded(args[3], 0, 1440)
    calories = parse_bounded(args[4], 0, 10000)
    if ident is None:
        return "ERR ARG"
    if date is None:
        return "ERR DATE"
    if steps is None or sleep is None or calories is None:
        return "ERR DOMAIN"
    stress = parse_bounded(args[5], 1, 10) if len(args) == 6 else None
    if stress is None:
        return "ERR DOMAIN" if len(args) == 6 else "ERR ARG"
    if state.contains(ident):
        return "ERR DUP"
    record = Record(ident, date, steps, sleep, calories, stress)
    state.put(record)
    history.push(state, {"kind": "add", "id": ident})
    return "OK ADD %d" % ident


def cmd_update(state, args):
    if len(args) != 3:
        return "ERR ARG"
    ident = parse_int(args[0])
    if ident is None or ident < 1:
        return "ERR ARG"
    field = field_name(args[1])
    if field is None:
        return "ERR ARG"
    value = parse_int(args[2])
    if value is None:
        return "ERR ARG"
    low, high = 0, 100000 if field == "steps" else 1440
    if field == "calories":
        high = 10000
    if field == "stress":
        low, high = 1, 10
    if value < low or value > high:
        return "ERR DOMAIN"
    record = state.get(ident)
    if record is None:
        return "ERR NOT_FOUND"
    old = getattr(record, field)
    setattr(record, field, value)
    history.push(state, {"kind": "update", "id": ident,
                         "field": field, "old": old})
    return "OK UPDATE %d %s %d" % (ident, field, value)


def cmd_del(state, args):
    if len(args) != 1:
        return "ERR ARG"
    ident = parse_int(args[0])
    if ident is None or ident < 1:
        return "ERR ARG"
    record = state.get(ident)
    if record is None:
        return "ERR NOT_FOUND"
    saved = record.copy()
    state.remove(ident)
    history.push(state, {"kind": "del", "record": saved})
    return "OK DEL %d" % ident
