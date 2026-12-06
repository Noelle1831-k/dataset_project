"""Core match container, player registry and lookup helpers."""

MAX_PLAYERS = 32
MAX_PLAYS = 256
MAX_FOULS = 256
MAX_HISTORY = 512

SPORTS = ("SOCCER", "BASKET", "HOCKEY")


def sport_index(name):
    for i in range(len(SPORTS)):
        if SPORTS[i] == name:
            return i
    return -1


def new_match():
    match = {
        "init": False,
        "sport": -1,
        "teams": ["", ""],
        "score": [0, 0],
        "players": [],
        "play_log": [],
        "plays": 0,
        "fouls": 0,
    }
    return match


def team_index(match, name):
    for i in range(2):
        if match["teams"][i] == name:
            return i
    return -1


def find_player(match, name):
    players = match["players"]
    for i in range(len(players)):
        if players[i]["name"] == name:
            return i
    return -1


def add_player(match, name, team):
    if len(match["players"]) >= MAX_PLAYERS:
        return -1
    match["players"].append({
        "name": name,
        "team": team,
        "pts": 0,
        "fouls": 0,
        "yellow": 0,
        "ejected": False,
    })
    return len(match["players"]) - 1


def count_ejected(match):
    total = 0
    for player in match["players"]:
        if player["ejected"]:
            total += 1
    return total


def play_points(match):
    total = 0
    for value in match["play_log"]:
        total += value
    return total


def sport_name(match):
    code = match["sport"]
    if code < 0 or code >= len(SPORTS):
        return ""
    return SPORTS[code]
