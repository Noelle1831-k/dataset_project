"""Aggregate statistics and fixed-format report lines."""
from parser import parse_category, parse_date
from query import scan


def median_of(values):
    n = len(values)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    pair = values[mid - 1] + values[mid]
    return pair // 2


def summarize(items):
    values = sorted(item.amount for item in items)
    count = len(values)
    if count == 0:
        return (0, 0, 0, 0, 0, 0)
    total = sum(values)
    mean = total // count
    return (count, total, mean, median_of(values), values[0], values[-1])


def handle_stat(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    category = parse_category(args[0], allow_star=True)
    if category is None:
        return ["ERR NAME"]
    date_lo = parse_date(args[1])
    if date_lo is None:
        return ["ERR DATE"]
    date_hi = parse_date(args[2])
    if date_hi is None:
        return ["ERR DATE"]
    if date_lo > date_hi:
        return ["ERR RANGE"]
    items = scan(store, category, date_lo, date_hi, 0, 100000000)
    count, total, mean, median, low, high = summarize(items)
    return ["STAT %d %d %d %d %d %d" % (count, total, mean, median, low, high)]
