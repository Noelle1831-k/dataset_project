"""Read-only query commands and deterministic report rendering."""

from parser import parse_int, valid_id, valid_sport
from store import find_team, find_player, active_roster
from analytics import team_stats
from ranking import ranking_rows


def team_line(state, team):
    count = team["player_count"]
    return "TEAM {} {} {} {} {} {} {} {} {} {}".format(
        team["id"],
        team["name"],
        team["sport"],
        team["budget"],
        count,
        team["wins"],
        team["draws"],
        team["losses"],
        team["wins"] * 3 + team["draws"],
        sum(
            player["rating"] + (3 if player["position"] == "GK" else
                                5 if player["position"] == "DEF" else
                                4 if player["position"] == "MID" else 6)
            for player in active_roster(state, team)
        ),
    )


def player_line(player):
    return "PLAYER {} {} {} {} {} {} {} {}".format(
        player["id"],
        player["name"],
        player["team_id"],
        player["position"],
        player["rating"],
        player["salary"],
        player["training"],
        player["apps"],
    )


def query_team(state, team_id):
    if not valid_id(team_id):
        return "ERR LIMIT"
    team = find_team(state, team_id)
    if team is None:
        return "ERR TEAM_NOT_FOUND"
    roster = sorted(
        active_roster(state, team),
        key=lambda player: (-player["rating"], player["id"]),
    )
    lines = [team_line(state, team)]
    for player in roster:
        lines.append(player_line(player))
    return "\n".join(lines)


def query_player(state, player_id):
    if not valid_id(player_id):
        return "ERR LIMIT"
    player = find_player(state, player_id)
    if player is None:
        return "ERR PLAYER_NOT_FOUND"
    return player_line(player)


def query_stats(state, team_id):
    if not valid_id(team_id):
        return "ERR LIMIT"
    team = find_team(state, team_id)
    if team is None:
        return "ERR TEAM_NOT_FOUND"
    stats = team_stats(state, team)
    return "STATS {} {} {} {} {} {} {} {} {} {}".format(
        team["id"],
        stats["players"],
        stats["payroll"],
        stats["average"],
        stats["median"],
        stats["maximum"],
        stats["goals_for"],
        stats["goals_against"],
        stats["win_bp"],
        stats["power"],
    )


def query_rank(state, sport, raw_limit):
    if not valid_sport(sport):
        return "ERR LIMIT"
    limit = parse_int(raw_limit)
    if limit is None:
        return "ERR SYNTAX"
    if limit < 1 or limit > 100:
        return "ERR VALUE"
    rows = ranking_rows(state, sport, limit)
    if not rows:
        return "RANK 0"
    lines = []
    for row in rows:
        team = row["team"]
        lines.append("R {} {} {} {} {} {} {}".format(
            row["position"],
            team["id"],
            row["points"],
            team["wins"],
            team["draws"],
            team["losses"],
            row["power"],
        ))
    return "\n".join(lines)


def cmd_query(state, args):
    if not args:
        return "ERR SYNTAX"
    kind = args[0]
    if kind == "TEAM":
        if len(args) != 2:
            return "ERR SYNTAX"
        return query_team(state, args[1])
    if kind == "PLAYER":
        if len(args) != 2:
            return "ERR SYNTAX"
        return query_player(state, args[1])
    if kind == "STATS":
        if len(args) != 2:
            return "ERR SYNTAX"
        return query_stats(state, args[1])
    if kind == "RANK":
        if len(args) != 3:
            return "ERR SYNTAX"
        return query_rank(state, args[1], args[2])
    return "ERR SYNTAX"
