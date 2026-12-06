"""State transitions for clubs, athletes and simulated fixtures."""

from parser import (
    valid_id,
    valid_name,
    valid_sport,
    valid_position,
    parse_int,
)
from store import (
    find_team,
    find_player,
    active_roster,
    team_power,
    new_team,
    new_player,
    clone_team,
    clone_player,
)
from history import record_action

MAX_TEAMS = 256
MAX_PLAYERS = 2048
MAX_ROSTER = 12


def error(code):
    return "ERR " + code


def cmd_init(state, history, args):
    if len(args) != 4:
        return error("SYNTAX")
    team_id, name, sport, raw_budget = args
    if not valid_id(team_id) or not valid_name(name) or not valid_sport(sport):
        return error("LIMIT")
    budget = parse_int(raw_budget)
    if budget is None:
        return error("SYNTAX")
    if budget < 0:
        return error("BUDGET")
    if find_team(state, team_id) is not None:
        return error("TEAM_EXISTS")
    if len(state["teams"]) >= MAX_TEAMS:
        return error("LIMIT")
    team = new_team(team_id, name, sport, budget)
    state["teams"].append(team)
    record_action(history, {"kind": "INIT", "team_id": team_id})
    return "OK INIT {} {}".format(team_id, budget)


def cmd_sign(state, history, args):
    if len(args) != 6:
        return error("SYNTAX")
    team_id, player_id, name, position, raw_salary, raw_rating = args
    if not valid_id(team_id) or not valid_id(player_id) or not valid_name(name):
        return error("LIMIT")
    if not valid_position(position):
        return error("VALUE")
    salary = parse_int(raw_salary)
    rating = parse_int(raw_rating)
    if salary is None or rating is None:
        return error("SYNTAX")
    if salary < 0:
        return error("SALARY")
    if rating < 1 or rating > 100:
        return error("RATING")
    team = find_team(state, team_id)
    if team is None:
        return error("TEAM_NOT_FOUND")
    if find_player(state, player_id) is not None:
        return error("PLAYER_EXISTS")
    if team["player_count"] >= MAX_ROSTER:
        return error("CAPACITY")
    if team["budget"] < salary:
        return error("BUDGET")
    if len(state["players"]) >= MAX_PLAYERS:
        return error("LIMIT")
    before_team = clone_team(team)
    team["budget"] -= salary
    team["player_count"] += 1
    player = new_player(player_id, name, team_id, position, salary, rating)
    state["players"].append(player)
    record_action(history, {
        "kind": "SIGN",
        "team_id": team_id,
        "team": before_team,
        "player_id": player_id,
    })
    return "OK SIGN {} {} {} {}".format(player_id, team_id, rating, team["budget"])


def cmd_train(state, history, args):
    if len(args) != 2:
        return error("SYNTAX")
    player_id, raw_units = args
    if not valid_id(player_id):
        return error("LIMIT")
    units = parse_int(raw_units)
    if units is None:
        return error("SYNTAX")
    if units < 1 or units > 10:
        return error("VALUE")
    player = find_player(state, player_id)
    if player is None:
        return error("PLAYER_NOT_FOUND")
    team = find_team(state, player["team_id"])
    if team is None:
        return error("TEAM_NOT_FOUND")
    cost = units * (player["rating"] + 25) * 10
    if team["budget"] < cost:
        return error("BUDGET")
    before_team = clone_team(team)
    before_player = clone_player(player)
    old_rating = player["rating"]
    player["rating"] = min(100, old_rating + units * 2)
    player["training"] += units
    team["budget"] -= cost
    record_action(history, {
        "kind": "TRAIN",
        "team_id": team["id"],
        "team": before_team,
        "player_id": player_id,
        "player": before_player,
    })
    return "OK TRAIN {} {} {} {}".format(
        player_id, old_rating, player["rating"], team["budget"]
    )


def cmd_release(state, history, args):
    if len(args) != 1:
        return error("SYNTAX")
    player_id = args[0]
    if not valid_id(player_id):
        return error("LIMIT")
    player = find_player(state, player_id)
    if player is None:
        return error("PLAYER_NOT_FOUND")
    team = find_team(state, player["team_id"])
    if team is None:
        return error("TEAM_NOT_FOUND")
    before_team = clone_team(team)
    before_player = clone_player(player)
    refund = player["salary"] // 2
    team["budget"] += refund
    if team["player_count"] > 0:
        team["player_count"] -= 1
    player["active"] = False
    record_action(history, {
        "kind": "RELEASE",
        "team_id": team["id"],
        "team": before_team,
        "player_id": player_id,
        "player": before_player,
    })
    return "OK RELEASE {} {} {}".format(player_id, refund, team["budget"])


def cmd_match(state, history, args):
    if len(args) != 2:
        return error("SYNTAX")
    home_id, away_id = args
    if not valid_id(home_id) or not valid_id(away_id):
        return error("LIMIT")
    if home_id == away_id:
        return error("SAME_TEAM")
    home = find_team(state, home_id)
    away = find_team(state, away_id)
    if home is None or away is None:
        return error("TEAM_NOT_FOUND")
    if home["sport"] != away["sport"]:
        return error("SPORT")
    home_roster = active_roster(state, home)
    away_roster = active_roster(state, away)
    if not home_roster or not away_roster:
        return error("ROSTER")
    home_power = team_power(state, home)
    away_power = team_power(state, away)
    home_goals = (home_power * 3 + 60) // 100
    away_goals = (away_power * 3 + 20) // 100
    before_home = clone_team(home)
    before_away = clone_team(away)
    home["gf"] += home_goals
    home["ga"] += away_goals
    away["gf"] += away_goals
    away["ga"] += home_goals
    if home_goals > away_goals:
        home["wins"] += 1
        away["losses"] += 1
        result = "HOME"
    elif home_goals < away_goals:
        away["wins"] += 1
        home["losses"] += 1
        result = "AWAY"
    else:
        home["draws"] += 1
        away["draws"] += 1
        result = "DRAW"
    record_action(history, {
        "kind": "MATCH",
        "team_a_id": home_id,
        "team_a": before_home,
        "team_b_id": away_id,
        "team_b": before_away,
    })
    return "OK MATCH {} {} {} {} {}".format(
        home_id, away_id, home_goals, away_goals, result
    )
