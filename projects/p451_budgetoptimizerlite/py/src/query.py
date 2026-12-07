"""Filtering, listing and predicate driven range scans."""

import parser


def _row(e):
    return "ENTRY %s %s %d %s %d %d %d" % (
        e.eid, e.kind, e.amount, e.cat, e.goal, e.prio, e.balance())


def _select(st, kind):
    out = []
    for eid in st.ids_sorted():
        e = st.find(eid)
        if kind == "ALL" or e.kind == kind:
            out.append(e)
    return out


def list_entries(st, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    selector, code = parser.parse_selector(tokens[1])
    if code is not None:
        cat, cat_code = parser.parse_cat(tokens[1])
        if cat_code is not None:
            return ["ERR " + cat_code]
        return list_category_rows(st, cat)
    rows = _select(st, selector)
    lines = []
    for e in rows:
        lines.append(_row(e))
    lines.append("TOTAL %d" % len(rows))
    return lines


def list_category_rows(st, cat):
    rows = st.by_category(cat)
    lines = []
    for e in rows:
        lines.append(_row(e))
    lines.append("SUBCAT %s %d" % (cat, len(rows)))
    return lines


def scan_range(st, low, high):
    """Entries whose amount falls inside the inclusive [low, high] band."""
    hits = []
    for eid in st.ids_sorted():
        e = st.find(eid)
        if e.amount < low:
            continue
        if e.amount > high:
            continue
        hits.append(e)
    return hits


def over_goal(st):
    hits = []
    for e in st.expenses():
        if e.goal <= 0:
            continue
        if e.amount > e.goal:
            hits.append(e)
    return hits
