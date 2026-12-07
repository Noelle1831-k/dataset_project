"""Range scans, category filters and listing formatting."""

import parser


def passes(event, cat, lo, hi):
    """Predicate: category match plus inclusive score band."""
    if cat != "ALL" and event.cat != cat:
        return False
    if event.score < lo:
        return False
    if event.score > hi:
        return False
    return True


def row_text(event):
    return "%d %s %s %d %d" % (event.eid, event.host, event.cat, event.score, event.ts)


def scan(store, cat, lo, hi):
    rows = []
    for eid in store.ids():
        event = store.get(eid)
        if passes(event, cat, lo, hi):
            rows.append(event)
    return rows


def cmd_find(store, args):
    if len(args) != 3:
        return ["ERR E_CMD"]
    cat = args[0]
    if cat != "ALL" and not parser.valid_category(cat):
        return ["ERR E_CAT"]
    lo = parser.parse_int(args[1], parser.SCORE_MIN, parser.SCORE_MAX)
    if lo is None:
        return ["ERR E_RANGE"]
    hi = parser.parse_int(args[2], parser.SCORE_MIN, parser.SCORE_MAX)
    if hi is None:
        return ["ERR E_RANGE"]
    if lo > hi:
        return ["ERR E_RANGE"]
    rows = scan(store, cat, lo, hi)
    lines = ["OK " + str(len(rows))]
    for event in rows:
        lines.append(row_text(event))
    return lines
