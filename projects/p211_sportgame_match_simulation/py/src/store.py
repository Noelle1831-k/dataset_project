"""Core match container, squad lookup and derived team power helpers."""

import parser as prs


def new_state():
    return {
        "ready": False,
        "sport": "",
        "home": "",
        "away": "",
        "venue": "",
        "weather": "",
        "total_ticks": 0,
        "tick": 0,
        "score": {"HOME": 0, "AWAY": 0},
        "momentum": 0,
        "players": [],
        "events": [],
        "rng": 20261104,
        "finished": False,
    }


def side_name(state, side):
    if side == "HOME":
        return state["home"]
    return state["away"]


def opponent(side):
    if side == "HOME":
        return "AWAY"
    return "HOME"


def team_side(state, name):
    if not state["ready"]:
        return None
    if name == state["home"]:
        return "HOME"
    if name == state["away"]:
        return "AWAY"
    return None


def roster(state, side):
    squad = []
    for player in state["players"]:
        if player["team"] == side:
            squad.append(player)
    return squad


def find_player(state, name):
    for player in state["players"]:
        if player["name"] == name:
            return player
    return None


def effective(value, stamina):
    return (value * (60 + stamina)) // 100


def team_attack(state, side):
    squad = roster(state, side)
    if len(squad) == 0:
        return 60
    total = 0
    for player in squad:
        total += effective(player["attack"], player["stamina"])
    return total


def team_defense(state, side):
    squad = roster(state, side)
    if len(squad) == 0:
        return 60
    total = 0
    for player in squad:
        total += effective(player["defense"], player["stamina"])
    return total


def scoring_player(state, side, index):
    squad = roster(state, side)
    if len(squad) == 0:
        return None
    return squad[index % len(squad)]


def sport_points(sport, roll):
    if sport == "SOCCER" or sport == "HOCKEY":
        return 1
    if sport == "BASKET":
        if roll % 7 == 0:
            return 3
        return 2
    return prs.clamp(roll % 4, 0, 3)
