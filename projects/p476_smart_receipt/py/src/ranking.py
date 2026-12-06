"""Deterministic multi-key ranking and top-K selection."""
from parser import parse_int, parse_category, parse_date, format_date
from query import scan, project

RANK_LIMIT = 100


def rank_key(receipt):
    return (-receipt.amount, receipt.rid)


def sort_ranked(items):
    ordered = sorted(items, key=rank_key)
    return ordered


def handle_top(store, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    k = parse_int(args[0], 1, RANK_LIMIT)
    if k is None:
        return ["ERR LIMIT"]
    category = parse_category(args[1], allow_star=True)
    if category is None:
        return ["ERR NAME"]
    date_lo = parse_date(args[2])
    if date_lo is None:
        return ["ERR DATE"]
    date_hi = parse_date(args[3])
    if date_hi is None:
        return ["ERR DATE"]
    if date_lo > date_hi:
        return ["ERR RANGE"]
    found = scan(store, category, date_lo, date_hi, 0, 100000000)
    ordered = sort_ranked(found)[:k]
    lines = ["TOP %d" % len(ordered)]
    for receipt in ordered:
        lines.append(project(receipt))
    return lines

