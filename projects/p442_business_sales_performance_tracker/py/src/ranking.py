"""Deterministic multi-key aggregation, goal ratios, and top-K ranking."""

import parser
import store


def aggregate(ledger, month):
    """Per-rep achieved cents and units for the optional month filter."""
    totals = {}
    for rec in store.list_sales(ledger):
        if month != 0 and rec["month"] != month:
            continue
        rep = rec["rep"]
        if rep not in totals:
            totals[rep] = {"amount": 0, "units": 0}
        totals[rep]["amount"] += rec["amount"]
        totals[rep]["units"] += rec["units"]
    return totals


def ratio_bp(achieved, target):
    """Integer basis points of goal attainment, 0 without a positive goal."""
    if target is None or target <= 0:
        return 0
    return (achieved * 10000) // target


def rank_rows(ledger, totals, limit):
    """Sort achieved desc, units desc, rep asc; truncate to limit."""
    reps = list(totals.keys())
    reps.sort(key=lambda r: (-totals[r]["amount"], -totals[r]["units"], r))
    rows = []
    pos = 1
    for rep in reps:
        if len(rows) >= limit:
            break
        agg = totals[rep]
        target = store.get_goal(ledger, rep)
        bp = ratio_bp(agg["amount"], target)
        rows.append((pos, rep, agg["amount"], agg["units"], bp))
        pos += 1
    return rows


def format_rank(row):
    """Stable RANK row rendering."""
    pos, rep, amount, units, bp = row
    return "RANK %d %s %d %d %d" % (pos, rep, amount, units, bp)


def run_rank(ledger, tokens):
    """RANK <month|0> <k>."""
    if parser.arity(tokens) != 2:
        return "ERR SYNTAX"
    code, month = parser.check_month(tokens[1], True)
    if code != "OK":
        return code
    code, limit = parser.check_amount(tokens[2], 100)
    if code != "OK":
        return code
    if limit < 1:
        return "ERR RANGE"
    totals = aggregate(ledger, month)
    rows = rank_rows(ledger, totals, limit)
    if len(rows) == 0:
        return "NONE"
    return "\n".join(format_rank(row) for row in rows)
