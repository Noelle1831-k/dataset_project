"""Deterministic multi key ranking with exact integer scores."""

import parser

MAX_TOPN = 64


def score_of(e):
    base = e.amount
    if e.kind == "expense":
        base = e.amount + e.goal
    return base * 100 + e.prio


def candidates(entries, selector):
    out = []
    for e in entries:
        if selector == "ALL" or e.kind == selector:
            out.append(e)
    return out


def rank_rows(entries, selector, topn):
    """Sort by score desc then id asc; slice to topn."""
    pool = candidates(entries, selector)
    ordered = sorted(pool, key=lambda e: (-score_of(e), e.eid))
    keep = ordered[:topn]
    return keep


def format_rows(rows):
    lines = []
    pos = 1
    for e in rows:
        lines.append("RANK %d %s %s %d %s %d %d %d" % (
            pos, e.eid, e.kind, e.amount, e.cat, e.goal, e.prio, score_of(e)))
        pos += 1
    return lines


def rank(st, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    selector, code = parser.parse_selector(tokens[1])
    if code is not None:
        return ["ERR " + code]
    topn, code = parser.parse_count(tokens[2], MAX_TOPN)
    if code is not None:
        return ["ERR " + code]
    entries = []
    for eid in st.ids_sorted():
        entries.append(st.find(eid))
    rows = rank_rows(entries, selector, topn)
    lines = format_rows(rows)
    lines.append("RANKED %d %d" % (len(rows), len(entries)))
    return lines
