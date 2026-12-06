"""Filtering, range scans and listing for the expense ledger."""

from parser import parse_amount, parse_category


def sorted_items(store):
    """Collect expenses as (id, record) pairs ordered by date then id."""
    pairs = []
    for eid in store.items:
        pairs.append((eid, store.items[eid]))
    pairs.sort(key=lambda pair: (pair[1]["date"], pair[0]))
    return pairs


def filter_items(store, category, low, high):
    """Apply optional category and inclusive amount bounds."""
    selected = []
    for eid, record in sorted_items(store):
        if category is not None and record["cat"] != category:
            continue
        if record["amount"] < low or record["amount"] > high:
            continue
        selected.append((eid, record))
    return selected


def cmd_list(store, args):
    """Emit an ordered list, optionally filtered by category and amount range."""
    category = None
    low = 0
    high = 1000000000
    if len(args) == 1:
        category = parse_category(args[0])
        if category is None:
            return ["ERR CAT"]
    elif len(args) == 3:
        category = parse_category(args[0])
        if category is None:
            return ["ERR CAT"]
        low = parse_amount(args[1])
        if low is None:
            return ["ERR AMOUNT"]
        high = parse_amount(args[2])
        if high is None:
            return ["ERR AMOUNT"]
        if low > high:
            return ["ERR RANGE"]
    elif len(args) != 0:
        return ["ERR ARG_COUNT"]
    picked = filter_items(store, category, low, high)
    lines = ["LIST " + str(len(picked))]
    for eid, record in picked:
        lines.append("E " + eid + " " + record["cat"] + " " +
                     str(record["amount"]) + " " + str(record["date"]))
    return lines


def spend_by_category(store):
    """Map every expense category to its integer total."""
    totals = {}
    for eid in store.items:
        record = store.items[eid]
        cat = record["cat"]
        if cat in totals:
            totals[cat] += record["amount"]
        else:
            totals[cat] = record["amount"]
    return totals
