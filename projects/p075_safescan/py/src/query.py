"""Read-only projections: single artifact reports and filtered listings."""

from parser import parse_bounded

SCOPES = ("ALL", "FILE", "APP", "SYS")


def format_show(item):
    return "SHOW %d KIND=%s SIZE=%d HASH=%s SCORE=%d STATUS=%s TAMPERED=%d ALERTS=%d" % (
        item["id"],
        item["kind"],
        item["size"],
        item["hash"],
        item["score"],
        item["status"],
        item["tampered"],
        item["alerts"],
    )


def cmd_show(tokens, store):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    status, item_id = parse_bounded(tokens[0], 1, 9999)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR ARG"
    item = store.get(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    return format_show(item)


def parse_scope(token):
    scope = token.upper()
    for known in SCOPES:
        if scope == known:
            return known
    return ""


def matches(item, scope, min_score):
    if scope != "ALL" and item["kind"] != scope:
        return False
    return item["score"] >= min_score


def cmd_list(tokens, store):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    scope = parse_scope(tokens[0])
    if not scope:
        return "ERR ARG"
    status, min_score = parse_bounded(tokens[1], 0, 100)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR RANGE"
    rows = []
    for item in store.sorted_items():
        if matches(item, scope, min_score):
            rows.append(item)
    lines = ["LIST %d" % len(rows)]
    for item in rows:
        lines.append("ITEM %d %s %d %s" % (item["id"], item["kind"], item["score"], item["status"]))
    return "\n".join(lines)
