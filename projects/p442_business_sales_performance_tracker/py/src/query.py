"""Filtered listing across rep, month, and region dimensions."""

import parser
import store


def matches(rec, rep, month, region):
    """Predicate for a single active sale row."""
    if rep != "ALL" and rec["rep"] != rep:
        return False
    if month != 0 and rec["month"] != month:
        return False
    if region != "ALL" and rec["region"] != region:
        return False
    return True


def select_rows(ledger, rep, month, region):
    """All matching rows sorted by amount descending, then id ascending."""
    rows = []
    for rec in store.list_sales(ledger):
        if matches(rec, rep, month, region):
            rows.append(rec)
    rows.sort(key=lambda r: (-r["amount"], r["id"]))
    return rows


def format_row(rec):
    """Stable SALE row rendering."""
    return "SALE %s %s %s %d %d %d" % (
        rec["id"],
        rec["rep"],
        rec["region"],
        rec["amount"],
        rec["units"],
        rec["month"],
    )


def run_query(ledger, tokens):
    """QUERY <rep|ALL> <month|0> <region|ALL>."""
    if parser.arity(tokens) != 3:
        return "ERR SYNTAX"
    rep = tokens[1]
    if rep != "ALL":
        code, rep = parser.check_ident(rep)
        if code != "OK":
            return code
    code, month = parser.check_month(tokens[2], True)
    if code != "OK":
        return code
    region = tokens[3]
    if region != "ALL":
        code, region = parser.check_ident(region)
        if code != "OK":
            return code
    rows = select_rows(ledger, rep, month, region)
    if len(rows) == 0:
        return "NONE"
    return "\n".join(format_row(rec) for rec in rows)
