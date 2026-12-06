"""Deterministic multi-key ranking used by the TOPK command."""

from parser import is_int_token, parse_int, valid_metric, metric_value

MAX_K = 100


def topk(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    metric = args[0]
    if not valid_metric(metric):
        return ["ERR BAD_METRIC"]
    if not is_int_token(args[1]):
        return ["ERR BAD_VALUE"]
    k = parse_int(args[1])
    if k is None:
        return ["ERR BAD_VALUE"]
    if k < 1 or k > MAX_K:
        return ["ERR LIMIT"]
    ranked = []
    for body in store.bodies.values():
        ranked.append((metric_value(body, metric), body.bid))
    ranked.sort(key=lambda pair: (-pair[0], pair[1]))
    emitted = k if k < len(ranked) else len(ranked)
    lines = []
    index = 0
    while index < emitted:
        value, bid = ranked[index]
        lines.append("%d %s %d" % (index + 1, bid, value))
        index += 1
    lines.append("END %d" % emitted)
    return lines
