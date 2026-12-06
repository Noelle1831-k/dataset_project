"""Filtering, range scans and record projection."""
from parser import parse_id, parse_amount, parse_date, parse_category, format_date


def project(receipt):
    return "REC %s %s %s %d %s" % (receipt.rid, format_date(receipt.date),
                                   receipt.merchant, receipt.amount,
                                   receipt.category)


def in_window(receipt, category, date_lo, date_hi, amount_lo, amount_hi):
    if category != "*" and receipt.category != category:
        return False
    if receipt.date < date_lo or receipt.date > date_hi:
        return False
    if receipt.amount < amount_lo or receipt.amount > amount_hi:
        return False
    return True


def scan(store, category, date_lo, date_hi, amount_lo, amount_hi):
    found = []
    for receipt in store.all_items():
        if in_window(receipt, category, date_lo, date_hi, amount_lo, amount_hi):
            found.append(receipt)
    return found


def handle_get(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    rid = parse_id(args[0])
    if rid is None:
        return ["ERR ID"]
    receipt = store.get(rid)
    if receipt is None:
        return ["ERR NOTFOUND"]
    return [project(receipt)]


def handle_list(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    category = parse_category(args[0], allow_star=True)
    if category is None:
        return ["ERR NAME"]
    low = parse_amount(args[1], allow_zero=True)
    if low is None:
        return ["ERR AMOUNT"]
    high = parse_amount(args[2], allow_zero=True)
    if high is None:
        return ["ERR AMOUNT"]
    if low > high:
        return ["ERR RANGE"]
    found = scan(store, category, 0, 99999999, low, high)
    found.sort(key=lambda r: (-r.amount, r.rid))
    lines = ["LIST %d" % len(found)]
    for receipt in found:
        lines.append(project(receipt))
    return lines

