"""Deterministic multi-key ranking with explicit tie-breaking."""

from parser import parse_bounded
import store


def build_rows(state):
    """Materialize sortable rows: score desc, events desc, name asc."""
    rows = []
    for side in (store.HOME, store.AWAY):
        name = store.team_name(state, side)
        rows.append([name, store.team_score(state, side), store.team_events(state, side)])
    return rows


def sort_key(row):
    score, events, name = row[1], row[2], row[0]
    return (-score, -events, name.upper(), name)


def rank_rows(rows, top_k):
    ordered = sorted(rows, key=sort_key)
    if top_k < len(ordered):
        return ordered[:top_k]
    return ordered


def handle_rank(state, args):
    if not state["active"]:
        return ["ERR STATE"]
    if len(args) > 1:
        return ["ERR RANK_ARGS"]
    top_k = 2
    if len(args) == 1:
        top_k = parse_bounded(args[0], 1, 64)
        if top_k is None:
            return ["ERR RANK_RANGE"]
    rows = build_rows(state)
    ordered = rank_rows(rows, top_k)
    lines = ["OK RANK n=%d" % len(ordered)]
    position = 1
    for row in ordered:
        lines.append("ROW %d %s %d %d" % (position, row[0], row[1], row[2]))
        position += 1
    return lines
