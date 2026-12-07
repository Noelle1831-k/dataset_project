"""Urgency scoring, deterministic ordering and top-K queue rendering."""

from parser import parse_k

STATE_BONUS = {"OPEN": 400, "PENDING": 250, "RESOLVED": 100, "CLOSED": 0}


def score(item):
    bonus = STATE_BONUS[item.state]
    return item.priority * 1000 + item.minutes // 20 + item.escalated * 250 + bonus


def order_key(item):
    return (-score(item), item.tid)


def sort_items(items):
    return sorted(items, key=order_key)


def rank_less(left, right):
    a = score(left)
    b = score(right)
    if a != b:
        return a > b
    return left.tid < right.tid


def run_top(store, args):
    if len(args) != 1:
        return False, ["ERR SYNTAX"]
    k = parse_k(args[0])
    if k is None:
        return False, ["ERR K"]
    ordered = sort_items(store.items)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    lines = ["OK TOP %d" % limit]
    index = 0
    while index < limit:
        item = ordered[index]
        lines.append("R %d %s %d" % (index + 1, item.tid, score(item)))
        index += 1
    return True, lines
