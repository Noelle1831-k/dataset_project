"""Province filtering, range scanning and multi-key leaderboard ordering."""

import domain
from lexer import ParseError, parse_int, parse_word

FILTER_KEYS = ("owned", "min_def", "sort", "top")


def parse_query(args):
    """Validate FILTER arguments into a normalized query dictionary."""
    for key in args:
        if key not in FILTER_KEYS:
            raise ParseError("ARG")
    mode = parse_word(args["owned"]) if "owned" in args else "any"
    if mode not in ("any", "yes", "no"):
        raise ParseError("ARG")
    min_def = parse_int(args["min_def"]) if "min_def" in args else 0
    if min_def < 0 or min_def > 10000:
        raise ParseError("RANGE")
    sort = parse_word(args["sort"]) if "sort" in args else "def"
    if sort not in domain.SORT_KEYS:
        raise ParseError("ARG")
    top = parse_int(args["top"]) if "top" in args else 0
    if top < 0 or top > 100:
        raise ParseError("RANGE")
    return {"owned": mode, "min_def": min_def, "sort": sort, "top": top}


def select_provinces(state, query):
    """Apply ownership and defense predicates, then order the leaderboard."""
    rows = []
    for row in domain.WORLD:
        owned = row[0] in state.owned
        if query["owned"] == "yes" and not owned:
            continue
        if query["owned"] == "no" and owned:
            continue
        if row[2] < query["min_def"]:
            continue
        rows.append(row)
    if query["sort"] == "id":
        rows.sort(key=lambda row: row[0])
    else:
        column = {"def": 2, "income": 3, "loot": 4}[query["sort"]]
        rows.sort(key=lambda row: (-row[column], row[0]))
    if query["top"] > 0:
        rows = rows[: query["top"]]
    return rows


def render_filter(state, args):
    """Render OK header plus one canonical T record per selected province."""
    query = parse_query(args)
    rows = select_provinces(state, query)
    lines = ["OK FILTER count=%d" % len(rows)]
    for rank, row in enumerate(rows, 1):
        mark = 1 if row[0] in state.owned else 0
        lines.append(
            "T rank=%d id=%d name=%s def=%d income=%d loot=%d owned=%d"
            % (rank, row[0], row[1], row[2], row[3], row[4], mark)
        )
    return lines
