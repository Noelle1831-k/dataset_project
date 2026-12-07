"""Deterministic multi-key team ranking with stable tie-breaking."""

import analytics
import parser


def compare_rows(left, right):
    if left["rating"] != right["rating"]:
        return left["rating"] > right["rating"]
    if left["goals"] != right["goals"]:
        return left["goals"] > right["goals"]
    if left["mean_poss"] != right["mean_poss"]:
        return left["mean_poss"] > right["mean_poss"]
    return left["tid"] < right["tid"]


def insert_row(rows, row):
    cursor = 0
    while cursor < len(rows) and not compare_rows(row, rows[cursor]):
        cursor += 1
    rows.insert(cursor, row)


def build_rows(st):
    rows = []
    for team in st.teams:
        if not team.active:
            continue
        agg = analytics.aggregate(st, team.tid)
        rows.append({
            "tid": team.tid,
            "rating": agg["rating"],
            "goals": agg["goals"],
            "mean_poss": agg["mean_poss"],
        })
    return rows


def rank_teams(st, limit):
    rows = build_rows(st)
    ordered = []
    for row in rows:
        insert_row(ordered, row)
    if limit > len(ordered):
        limit = len(ordered)
    if limit <= 0:
        return ["OK RANK EMPTY"]
    lines = []
    position = 1
    for row in ordered[:limit]:
        lines.append("RANK " + str(position) + " " + row["tid"] + " " + str(row["rating"]))
        position += 1
    return lines


def cmd_rank(st, args):
    if len(args) != 1:
        return ["ERR USAGE"]
    ok, value = parser.parse_int(args[0])
    if not ok:
        return ["ERR BAD_ARG"]
    if value < 1 or value > 1000:
        return ["ERR BAD_ARG"]
    return rank_teams(st, value)
