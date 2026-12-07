"""Command router and stdin/stdout execution loop."""

import sys

from parser import (tokenize, parse_int, parse_amount, parse_day,
                    parse_budget, parse_id, parse_rank_k, valid_category)
from store import (new_store, category_totals, get_budget)
import mutations
import history as hist
import query
import ranking
import analytics


def handle_add(store, stack, toks):
    """ADD <id> <category> <amount> <day>."""
    if len(toks) != 5:
        return "ERR ARG_COUNT"
    eid = parse_id(toks[1])
    amount = parse_amount(toks[3])
    day = parse_day(toks[4])
    if eid is None or amount is None or day is None:
        return "ERR BAD_ARG"
    if not valid_category(toks[2]):
        return "ERR BAD_CAT"
    return mutations.add_expense(store, eid, toks[2], amount, day, stack)


def handle_update(store, stack, toks):
    """UPDATE <id> <amount> <day>."""
    if len(toks) != 4:
        return "ERR ARG_COUNT"
    eid = parse_id(toks[1])
    amount = parse_amount(toks[2])
    day = parse_day(toks[3])
    if eid is None or amount is None or day is None:
        return "ERR BAD_ARG"
    return mutations.update_expense(store, eid, amount, day, stack)


def handle_del(store, stack, toks):
    """DEL <id>."""
    if len(toks) != 2:
        return "ERR ARG_COUNT"
    eid = parse_id(toks[1])
    if eid is None:
        return "ERR BAD_ARG"
    return mutations.del_expense(store, eid, stack)


def handle_budget(store, stack, toks):
    """BUDGET <category> <cents>."""
    if len(toks) != 3:
        return "ERR ARG_COUNT"
    if not valid_category(toks[1]):
        return "ERR BAD_CAT"
    cents = parse_budget(toks[2])
    if cents is None:
        return "ERR BAD_ARG"
    return mutations.set_category_budget(store, toks[1], cents, stack)


def handle_list(store):
    """LIST: ascending-id dump followed by totals."""
    lines = []
    items = query.all_items(store)
    for item in items:
        lines.append("ITEM %d %s %d %d" % (item["id"], item["category"],
                                           item["amount"], item["day"]))
    lines.append("TOTAL %d %d" % (len(items), query.total_amount(store)))
    return lines


def handle_rank(store, toks):
    """RANK <k>: top-k categories by spend."""
    if len(toks) != 2:
        return ["ERR ARG_COUNT"]
    k = parse_rank_k(toks[1])
    if k is None:
        return ["ERR BAD_ARG"]
    totals = category_totals(store)
    rows = ranking.category_rank(totals, store["budgets"], k)
    lines = []
    for row in rows:
        lines.append("RANK %s %d %d %d" % (row["name"], row["spend"],
                                           row["budget"], row["delta"]))
    return lines


def handle_report(store):
    """REPORT: header, category detail lines, advice lines."""
    totals = category_totals(store)
    rows = query.category_rows(store, totals)
    ordered = ranking.sort_rows(rows)
    header = analytics.build_report(store, totals, ordered)
    lines = [analytics.format_header(header)]
    for row in ordered:
        lines.append(analytics.format_cat(row, header["total"]))
    for tip in analytics.tip_rows(ordered):
        lines.append("TIP %s %s" % (tip["name"], tip["code"]))
    return lines


def dispatch(store, stack, line):
    """Route one input line to its handler; returns list of output lines."""
    toks = tokenize(line)
    if not toks:
        return []
    cmd = toks[0].upper()
    if cmd == "ADD":
        return [handle_add(store, stack, toks)]
    if cmd == "UPDATE":
        return [handle_update(store, stack, toks)]
    if cmd == "DEL":
        return [handle_del(store, stack, toks)]
    if cmd == "BUDGET":
        return [handle_budget(store, stack, toks)]
    if cmd == "UNDO":
        count = hist.undo_last(stack, lambda act: mutations.restore_action(store, act))
        return ["OK UNDO %d" % count]
    if cmd == "LIST":
        return handle_list(store)
    if cmd == "RANK":
        return handle_rank(store, toks)
    if cmd == "REPORT":
        return handle_report(store)
    return ["ERR UNKNOWN"]


def run(stream):
    """Read stdin line by line, emitting output lines."""
    store = new_store()
    stack = hist.new_history()
    while True:
        line = stream.readline()
        if not line:
            break
        text = line.strip()
        if not text:
            continue
        if text.upper() in ("QUIT", "EOF"):
            break
        for out in dispatch(store, stack, text):
            print(out)
    return 0


def main():
    """CLI entry point."""
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
