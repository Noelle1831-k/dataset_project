"""Read only projections: state summary, score, roster and event scans."""

import parser as prs
import store


def player_line(player):
    return "PLAYER %s %s %d %d %d %d" % (
        player["name"], player["team"], player["attack"],
        player["defense"], player["stamina"], player["points"])


def state_line(state):
    return "STATE tick=%d/%d home=%s:%d away=%s:%d momentum=%d weather=%s venue=%s players=%d" % (
        state["tick"], state["total_ticks"], state["home"], state["score"]["HOME"],
        state["away"], state["score"]["AWAY"], state["momentum"],
        state["weather"], state["venue"], len(state["players"]))


def query(state, args):
    if not state["ready"]:
        return ["ERR NOINIT"]
    if len(args) < 1:
        return ["ERR ARGS"]
    sub = prs.upper(args[0])
    if sub == "SCORE" and len(args) == 1:
        return ["SCORE %s %d %s %d" % (state["home"], state["score"]["HOME"],
                                       state["away"], state["score"]["AWAY"])]
    if sub == "TICKS" and len(args) == 1:
        return ["TICKS %d %d" % (state["tick"], state["total_ticks"])]
    if sub == "PLAYER" and len(args) == 2:
        found = store.find_player(state, args[1])
        if found is None:
            return ["ERR PLAYER"]
        return [player_line(found)]
    if sub == "ROSTER" and len(args) == 2:
        side = store.team_side(state, args[1])
        if side is None:
            return ["ERR TEAM"]
        squad = store.roster(state, side)
        lines = ["ROSTER %s %d" % (args[1], len(squad))]
        for player in squad:
            lines.append(player_line(player))
        return lines
    if sub == "EVENTS" and len(args) == 2:
        count = prs.parse_int(args[1], 1, 1000)
        if count is None:
            return ["ERR RANGE"]
        started = len(state["events"]) - count
        if started < 0:
            started = 0
        picked = state["events"][started:]
        lines = ["EVENTS %d" % len(picked)]
        for event in picked:
            lines.append("EVENT %d %s" % (event["tick"], event["text"]))
        return lines
    return ["ERR SUB"]
