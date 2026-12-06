"""Deterministic multi-key ranking for clubs and contracted players."""


def team_key(team):
    return (-team.points, -team.goal_diff(), -team.gf, team.team_id)


def player_key(player):
    return (-player.rating, player.salary, player.player_id)


def rank_teams(state):
    teams = list(state.teams.values())
    teams.sort(key=team_key)
    return teams


def rank_players(state, limit):
    players = list(state.players.values())
    players.sort(key=player_key)
    if limit < 0:
        return []
    return players[:limit]


def leader(state):
    clubs = rank_teams(state)
    if not clubs:
        return None
    return clubs[0]
