"""Filtering, range scans and listing predicates over the registry."""

from parser import valid_kind, valid_id, valid_metric, is_int_token, parse_int, metric_value
import analytics


def list_bodies(store, args):
    if len(args) == 0:
        selected = store.sorted_bodies()
    elif len(args) == 2 and args[0] == "KIND":
        if not valid_kind(args[1]):
            return ["ERR BAD_KIND"]
        selected = [body for body in store.sorted_bodies() if body.kind == args[1]]
    elif len(args) == 2 and args[0] == "PARENT":
        if not valid_id(args[1]):
            return ["ERR BAD_ID"]
        selected = [body for body in store.sorted_bodies() if body.parent == args[1]]
    else:
        return ["ERR SYNTAX"]
    lines = [" ".join(body.row()) for body in selected]
    lines.append("COUNT %d" % len(selected))
    return lines


def window(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    metric = args[0]
    if not valid_metric(metric):
        return ["ERR BAD_METRIC"]
    if not is_int_token(args[1]) or not is_int_token(args[2]):
        return ["ERR BAD_VALUE"]
    lo = parse_int(args[1])
    hi = parse_int(args[2])
    if lo is None or hi is None:
        return ["ERR BAD_VALUE"]
    if lo > hi:
        return ["ERR BAD_RANGE"]
    pairs = []
    for body in store.bodies.values():
        value = metric_value(body, metric)
        if value < lo or value > hi:
            continue
        pairs.append((value, body.bid))
    pairs.sort(key=lambda pair: (pair[0], pair[1]))
    lines = ["%s %d" % (bid, value) for value, bid in pairs]
    values = [value for value, _bid in pairs]
    lines.append(analytics.aggregate_line(values))
    return lines
