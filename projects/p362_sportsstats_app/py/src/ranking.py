"""Deterministic multi-key ranking and top-K selection."""

import parser
import store as st

METRICS = ("points", "minutes", "assists", "eff")


def player_totals(player):
    """Aggregate one player's record lines into integer metric totals."""
    total_points = 0
    total_minutes = 0
    total_assists = 0
    for rec in player["recs"].values():
        total_points += rec["points"]
        total_minutes += rec["minutes"]
        total_assists += rec["assists"]
    efficiency = total_points * 2 + total_assists * 3 + total_minutes // 10
    return {
        "points": total_points,
        "minutes": total_minutes,
        "assists": total_assists,
        "eff": efficiency,
    }


def do_rank(store, fields):
    """RANK metric k — descending metric, ascending player id on ties."""
    if len(fields) != 3:
        return ["ERR ARG"]
    metric = fields[1]
    if metric not in METRICS:
        return ["ERR METRIC"]
    k = parser.parse_int(fields[2], 1, 100000)
    if k is None:
        return ["ERR ARG"]
    entries = []
    for pid in st.player_ids(store):
        totals = player_totals(store["players"][pid])
        entries.append((totals[metric], pid))
    entries.sort(key=lambda pair: (-pair[0], pair[1]))
    shown = k if k < len(entries) else len(entries)
    lines = ["RANK %d" % shown]
    for pos in range(shown):
        value, pid = entries[pos]
        lines.append("R %d %d %d" % (pos + 1, pid, value))
    return lines
