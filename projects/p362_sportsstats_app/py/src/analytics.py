"""Aggregate statistics, integer mean/median and team report formatting."""

import parser
import store as st


def do_stats(store, fields):
    """STATS [team] — totals plus integer central tendency for point values."""
    if len(fields) > 2:
        return ["ERR ARG"]
    team = None
    if len(fields) == 2:
        if not parser.valid_ident(fields[1]):
            return ["ERR ARG"]
        team = fields[1]
    ids = st.player_ids(store, team)
    points = []
    total_points = 0
    total_minutes = 0
    total_assists = 0
    for pid in ids:
        player = store["players"][pid]
        for rec in player["recs"].values():
            points.append(rec["points"])
            total_points += rec["points"]
            total_minutes += rec["minutes"]
            total_assists += rec["assists"]
    records = len(points)
    if records == 0:
        mean = 0
        median = 0
        high = 0
        low = 0
    else:
        mean = total_points // records
        ordered = sorted(points)
        median = ordered[(records - 1) // 2]
        high = ordered[records - 1]
        low = ordered[0]
    line = "STATS %d %d %d %d %d %d %d %d %d" % (
        len(ids), records, total_points, total_minutes,
        total_assists, mean, median, high, low,
    )
    return [line]
