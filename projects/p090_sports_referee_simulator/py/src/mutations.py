"""Scoring and foul state transitions with invariant checks."""

from parser import parse_int, valid_name
from store import MAX_FOULS, MAX_PLAYERS, MAX_PLAYS, add_player, find_player, team_index, sport_name

PENALTY = ((0, 1, 2), (1, 2, 3), (2, 4, 6))
SCORE_MAX = (1, 3, 3)


def ensure_player(match, name, team):
    idx = find_player(match, name)
    if idx >= 0:
        return idx
    return add_player(match, name, team)


def do_score(match, team_name, player_name, points_text):
    team = team_index(match, team_name)
    if team < 0:
        return ["ERR TEAM"], None
    if not valid_name(player_name):
        return ["ERR PLAYER"], None
    limit = SCORE_MAX[match["sport"]]
    points = parse_int(points_text, 1, limit)
    if points is None:
        return ["ERR POINTS"], None
    idx = find_player(match, player_name)
    if idx >= 0 and match["players"][idx]["ejected"]:
        return ["ERR EJECTED"], None
    if idx >= 0 and match["players"][idx]["team"] != team:
        return ["ERR PLAYER"], None
    if match["plays"] >= MAX_PLAYS:
        return ["ERR CAPACITY"], None
    if idx < 0:
        if len(match["players"]) >= MAX_PLAYERS:
            return ["ERR CAPACITY"], None
        idx = add_player(match, player_name, team)
    player = match["players"][idx]
    player["pts"] += points
    match["score"][team] += points
    match["play_log"].append(points)
    match["plays"] += 1
    line = "OK SCORE %s team=%s pts=%d score=%d-%d" % (
        player_name, match["teams"][team], points, match["score"][0], match["score"][1])
    record = {
        "kind": "SCORE",
        "player": player_name,
        "team": team,
        "points": points,
        "ejected": False,
        "yellow_before": player["yellow"],
    }
    return [line], record


def do_foul(match, team_name, player_name, severity_text):
    team = team_index(match, team_name)
    if team < 0:
        return ["ERR TEAM"], None
    if not valid_name(player_name):
        return ["ERR PLAYER"], None
    severity = parse_int(severity_text, 1, 3)
    if severity is None:
        return ["ERR SEVERITY"], None
    idx = find_player(match, player_name)
    if idx >= 0 and match["players"][idx]["ejected"]:
        return ["ERR EJECTED"], None
    if idx >= 0 and match["players"][idx]["team"] != team:
        return ["ERR PLAYER"], None
    if match["fouls"] >= MAX_FOULS:
        return ["ERR CAPACITY"], None
    if idx < 0:
        if len(match["players"]) >= MAX_PLAYERS:
            return ["ERR CAPACITY"], None
        idx = add_player(match, player_name, team)
    player = match["players"][idx]
    yellow_before = player["yellow"]
    penalty = PENALTY[match["sport"]][severity - 1]
    player["fouls"] += 1
    yellow = yellow_before
    ejected = False
    if sport_name(match) == "SOCCER" and severity == 2:
        yellow += 1
        player["yellow"] = yellow
        if yellow >= 2:
            ejected = True
    elif severity == 3:
        ejected = True
    if ejected:
        player["ejected"] = True
    opponent = 1 - team
    match["score"][opponent] += penalty
    match["fouls"] += 1
    line = "OK FOUL %s team=%s sev=%d pen=%d score=%d-%d" % (
        player_name, match["teams"][team], severity, penalty,
        match["score"][0], match["score"][1])
    lines = [line]
    if ejected:
        lines.append("EJECT %s" % player_name)
    record = {
        "kind": "FOUL",
        "player": player_name,
        "team": team,
        "points": penalty,
        "ejected": ejected,
        "yellow_before": yellow_before,
    }
    return lines, record
