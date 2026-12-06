"""Core state containers, lookup and small state helpers."""

from parser import position_bonus


def create_state():
    return {"teams": [], "players": []}


def find_team(state, team_id):
    for team in state["teams"]:
        if team["id"] == team_id:
            return team
    return None


def find_player(state, player_id):
    for player in state["players"]:
        if player["active"] and player["id"] == player_id:
            return player
    return None


def find_player_any(state, player_id):
    for player in reversed(state["players"]):
        if player["id"] == player_id:
            return player
    return None


def active_roster(state, team):
    roster = []
    for player in state["players"]:
        if player["active"] and player["team_id"] == team["id"]:
            roster.append(player)
    return roster


def team_power(state, team):
    total = 0
    for player in active_roster(state, team):
        total += player["rating"] + position_bonus(player["position"])
    return total


def team_points(team):
    return team["wins"] * 3 + team["draws"]


def new_team(team_id, name, sport, budget):
    return {
        "id": team_id,
        "name": name,
        "sport": sport,
        "budget": budget,
        "wins": 0,
        "draws": 0,
        "losses": 0,
        "gf": 0,
        "ga": 0,
        "player_count": 0,
    }


def new_player(player_id, name, team_id, position, salary, rating):
    return {
        "id": player_id,
        "name": name,
        "team_id": team_id,
        "position": position,
        "salary": salary,
        "rating": rating,
        "training": 0,
        "apps": 0,
        "active": True,
    }


def clone_team(team):
    return dict(team)


def clone_player(player):
    return dict(player)


def remove_team(state, team_id):
    for index, team in enumerate(state["teams"]):
        if team["id"] == team_id:
            del state["teams"][index]
            return True
    return False
