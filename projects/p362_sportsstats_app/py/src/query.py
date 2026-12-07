"""Filtering, range scans and listing predicates for player state."""

import parser
import store as st


def do_show(store, fields):
    """SHOW pid — emit the player header plus match lines in match order."""
    if len(fields) != 2:
        return ["ERR ARG"]
    pid = parser.parse_int(fields[1], 1, 999999)
    if pid is None:
        return ["ERR ARG"]
    player = st.find_player(store, pid)
    if player is None:
        return ["ERR NO_ID"]
    lines = ["PLAYER %d %s %s %s" % (pid, player["name"], player["team"], player["role"])]
    matches = sorted(player["recs"].keys())
    for mid in matches:
        rec = player["recs"][mid]
        lines.append("REC %d %d %d %d" % (mid, rec["points"], rec["minutes"], rec["assists"]))
    return lines


def do_list(store, fields):
    """LIST [team] — list visible players sorted by ascending id."""
    if len(fields) > 2:
        return ["ERR ARG"]
    team = None
    if len(fields) == 2:
        if not parser.valid_ident(fields[1]):
            return ["ERR ARG"]
        team = fields[1]
    ids = st.player_ids(store, team)
    lines = ["LIST %d" % len(ids)]
    for pid in ids:
        player = store["players"][pid]
        lines.append("P %d %s %s %s" % (pid, player["name"], player["team"], player["role"]))
    return lines
