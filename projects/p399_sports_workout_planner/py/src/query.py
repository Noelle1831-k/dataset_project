"""Query routing for filtered listings, top-K ranks and reports."""

import parser
import store
import ranking
import analytics


def format_item(rec):
    return ("ITEM %s %s sets=%d reps=%d load=%d dur=%d sessions=%d score=%d" % (
        rec["id"], rec["type"], rec["sets"], rec["reps"], rec["load"],
        rec["duration"], rec["sessions"], ranking.record_score(rec)))


def filtered_records(state, kind):
    records = store.sorted_records(state)
    if kind is None:
        return records
    selected = []
    for rec in records:
        if rec["type"] == kind:
            selected.append(rec)
    return selected


def render_list(state, args):
    kind = args[0] if args else None
    records = filtered_records(state, kind)
    lines = ["LIST %d" % len(records)]
    for rec in records:
        lines.append(format_item(rec))
    return lines


def render_top(state, token):
    limit = parser.in_range(token, 1, 1000)
    if limit is None:
        return ["ERR BAD_ARG"]
    selected = ranking.top_records(state, limit)
    lines = ["RANK %d" % len(selected)]
    position = 1
    for rec in selected:
        lines.append("R %d %s %d" % (
            position, rec["id"], ranking.record_score(rec)))
        position += 1
    return lines


def execute(state, tokens):
    if not state["ready"]:
        return ["ERR NO_INIT"]
    mode, extra = parser.parse_query_mode(tokens)
    if extra == "BAD_TYPE":
        return ["ERR BAD_TYPE"]
    if extra == "BAD_QUERY":
        return ["ERR BAD_QUERY"]
    if extra == "SYNTAX":
        return ["ERR SYNTAX"]
    if mode == "LIST":
        return render_list(state, extra)
    if mode == "TOP":
        return render_top(state, tokens[2])
    if mode == "STATS":
        return [analytics.format_stats(state)]
    return analytics.format_tips(state)
