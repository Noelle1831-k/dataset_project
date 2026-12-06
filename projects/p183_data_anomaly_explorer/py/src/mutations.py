"""Create, update and delete transitions with invariant checks."""

from parser import parse_int, in_value_range, valid_ident, MAX_ID_LEN, MAX_METRIC_LEN
from store import has_point, insert_point, remove_point, overwrite_value, get_point
from history import record


def apply_add(store, hist, pid, metric, value_token):
    if not valid_ident(pid, MAX_ID_LEN) or not valid_ident(metric, MAX_METRIC_LEN):
        return ("ERR", "ERR ID")
    value = parse_int(value_token)
    if value is None or not in_value_range(value):
        return ("ERR", "ERR ARG")
    if has_point(store, pid):
        return ("ERR", "ERR DUP")
    if not insert_point(store, pid, metric, value):
        return ("ERR", "ERR CAP")
    record(hist, {"kind": "ADD", "id": pid})
    return ("OK", pid)


def apply_upd(store, hist, pid, value_token):
    if not valid_ident(pid, MAX_ID_LEN):
        return ("ERR", "ERR ID")
    value = parse_int(value_token)
    if value is None or not in_value_range(value):
        return ("ERR", "ERR ARG")
    item = get_point(store, pid)
    if item is None:
        return ("ERR", "ERR NOTFOUND")
    old_value = overwrite_value(store, pid, value)
    record(hist, {"kind": "UPD", "id": pid, "old": old_value})
    return ("OK", pid)


def apply_del(store, hist, pid):
    if not valid_ident(pid, MAX_ID_LEN):
        return ("ERR", "ERR ID")
    item = get_point(store, pid)
    if item is None:
        return ("ERR", "ERR NOTFOUND")
    removed = remove_point(store, pid)
    record(hist, {
        "kind": "DEL",
        "id": pid,
        "metric": removed["metric"],
        "value": removed["value"],
    })
    return ("OK", pid)
