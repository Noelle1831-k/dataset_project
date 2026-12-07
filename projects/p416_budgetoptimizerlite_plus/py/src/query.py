"""Range scans and predicate matching over the ledger."""

import parser


def matches(ent, kind_filter, lo, hi):
    """A row matches when its kind passes the filter and amount is in range."""
    if ent.amount < lo or ent.amount > hi:
        return False
    return kind_filter == "all" or ent.kind == kind_filter


def sort_key(ent):
    return (-ent.amount, ent.eid)


def run_list(store, toks):
    """Return (error_code, output_lines) for the LIST command."""
    if len(toks) != 4:
        return ("E_ARG", [])
    kind_filter = toks[1]
    if kind_filter != "inc" and kind_filter != "exp" and kind_filter != "all":
        return ("E_KIND", [])
    lo = parser.parse_bound(toks[2])
    if lo is None:
        return ("E_ARG", [])
    hi = parser.parse_bound(toks[3])
    if hi is None:
        return ("E_ARG", [])
    if lo > hi:
        return ("E_RANGE", [])
    rows = []
    for ent in store.items.values():
        if matches(ent, kind_filter, lo, hi):
            rows.append(ent)
    rows.sort(key=sort_key)
    lines = [ent.line() for ent in rows]
    lines.append("CNT %d" % len(rows))
    return (None, lines)
