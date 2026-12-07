"""Weighted risk scoring and deterministic top-K ranking."""

import parser
import query


def risk_of(event):
    """Integer risk value: severity scaled by the category weight."""
    weight = parser.category_weight(event.cat)
    return event.score * (100 + weight)


def order_key(event):
    """Total order: risk desc, score desc, host asc, id asc."""
    return (-risk_of(event), -event.score, event.host, event.eid)


def cmd_rank(store, args):
    if len(args) != 2:
        return ["ERR E_CMD"]
    k = parser.parse_int(args[0], 1, parser.K_MAX)
    if k is None:
        return ["ERR E_RANGE"]
    cat = args[1]
    if cat != "ALL" and not parser.valid_category(cat):
        return ["ERR E_CAT"]
    rows = query.scan(store, cat, parser.SCORE_MIN, parser.SCORE_MAX)
    if len(rows) == 0:
        return ["OK 0"]
    rows.sort(key=order_key)
    shown = k
    if shown > len(rows):
        shown = len(rows)
    lines = ["OK " + str(shown)]
    pos = 0
    while pos < shown:
        event = rows[pos]
        lines.append("%d %d %d %d %s" % (pos + 1, event.eid, risk_of(event), event.score, event.host))
        pos += 1
    return lines
