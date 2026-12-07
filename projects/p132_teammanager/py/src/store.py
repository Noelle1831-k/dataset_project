"""Core team state container, player records and power computation."""

ROLE_WEIGHTS = {"gk": 1, "def": 2, "mid": 3, "fwd": 4}


def new_state(budget, roster_limit):
    return {
        "budget": budget,
        "roster_limit": roster_limit,
        "tick": 0,
        "points": 0,
        "wins": 0,
        "draws": 0,
        "losses": 0,
        "matches": 0,
        "players": [],
    }


def find_player(state, pid):
    for player in state["players"]:
        if player["id"] == pid:
            return player
    return None


def make_player(pid, role, skill, salary):
    return {
        "id": pid,
        "role": role,
        "skill": skill,
        "fatigue": 0,
        "salary": salary,
    }


def role_weight(role):
    weight = ROLE_WEIGHTS.get(role)
    if weight is None:
        return 1
    return weight


def player_power(player):
    """Integer contribution of one player to the team's match power."""
    fresh = 100 - player["fatigue"]
    return (player["skill"] * role_weight(player["role"]) * fresh) // 100


def team_power(state):
    total = 0
    for player in state["players"]:
        total += player_power(player)
    return total


def role_count(state, role):
    count = 0
    for player in state["players"]:
        if player["role"] == role:
            count += 1
    return count


def clone_state(state):
    """Deep copy of the flat state so history snapshots cannot alias it."""
    players = []
    for player in state["players"]:
        players.append(dict(player))
    copy = dict(state)
    copy["players"] = players
    return copy
