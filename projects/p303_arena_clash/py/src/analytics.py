"""Aggregate team statistics and winner resolution."""

import parser as lex
import store as arena


def winner_of(st):
    red = st.team_score("RED")
    blue = st.team_score("BLUE")
    if red > blue:
        return "RED"
    if blue > red:
        return "BLUE"
    return "DRAW"


def do_stats(st, toks):
    if len(toks) != 1:
        return [lex.err("ARGS")]
    red = st.team_score("RED")
    blue = st.team_score("BLUE")
    best = 0
    for unit in st.fighters:
        if unit.score > best:
            best = unit.score
    return [
        "STATS " + str(st.tick) + " " + str(st.alive_count("RED"))
        + " " + str(st.alive_count("BLUE"))
        + " " + str(st.red_caps) + " " + str(st.blue_caps)
        + " " + str(st.total_dmg) + " " + str(red) + " " + str(blue)
        + " " + winner_of(st) + " " + str(best)
    ]
