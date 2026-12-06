"""Filtered ledger scans with deterministic multi-key ordering."""
from parser import MAX_AMOUNT, MAX_DAY, parse_int, valid_category, valid_kind


def query(store, args):
    if len(args) != 6:
        return "ERR SYNTAX"
    if args[0] not in ("IN", "EX", "ALL") or not valid_kind(args[0]) and args[0] != "ALL":
        return "ERR ARG"
    if not valid_category(args[1]) and args[1] != "ALL":
        return "ERR ARG"
    low = parse_int(args[2], 0, MAX_AMOUNT)
    high = parse_int(args[3], 0, MAX_AMOUNT)
    first_day = parse_int(args[4], 1, MAX_DAY)
    last_day = parse_int(args[5], 1, MAX_DAY)
    if None in (low, high, first_day, last_day) or low > high or first_day > last_day:
        return "ERR ARG"
    rows = []
    for txn in store.txns:
        if args[0] != "ALL" and txn["kind"] != args[0]:
            continue
        if args[1] != "ALL" and txn["cat"] != args[1]:
            continue
        if txn["amount"] < low or txn["amount"] > high:
            continue
        if txn["day"] < first_day or txn["day"] > last_day:
            continue
        rows.append(txn)
    rows.sort(key=lambda txn: (txn["day"], -txn["amount"], txn["id"]))
    total = 0
    for txn in rows:
        if txn["kind"] == "IN":
            total += txn["amount"]
        else:
            total -= txn["amount"]
    lines = ["RESULT %d" % len(rows)]
    for txn in rows:
        lines.append("TXN %d %s %s %d %d" %
                     (txn["id"], txn["kind"], txn["cat"], txn["amount"], txn["day"]))
    lines.append("TOTAL %d" % total)
    return "\n".join(lines)
