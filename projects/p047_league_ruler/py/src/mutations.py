"""State transitions for teams, contracts, matches, and releases."""

try:
    from .store import MAX_PLAYERS, MAX_TEAMS, Player, Team
except ImportError:
    from store import MAX_PLAYERS, MAX_TEAMS, Player, Team


def change_fanbase(team, delta):
    value = team.fanbase + delta
    team.fanbase = value if value > 0 else 0


def create_team(state, team_id, name, market):
    if not state.initialized:
        return "NO_INIT"
    if team_id in state.teams:
        return "EXISTS"
    if len(state.teams) >= MAX_TEAMS:
        return "LIMIT"
    state.teams[team_id] = Team(team_id, name, market, market * 1000)
    return None


def sign_player(state, player_id, team_id, name, role, rating, salary):
    if not state.initialized:
        return "NO_INIT"
    if player_id in state.players:
        return "EXISTS"
    team = state.teams.get(team_id)
    if team is None:
        return "NOT_FOUND"
    if len(state.players) >= MAX_PLAYERS:
        return "LIMIT"
    if salary > state.budget:
        return "BUDGET"
    if state.wage_bill + salary > state.wage_cap:
        return "WAGE_CAP"
    state.budget -= salary
    state.wage_bill += salary
    state.players[player_id] = Player(player_id, team_id, name, role, rating, salary)
    return None


def record_match(state, home_id, away_id, home_goals, away_goals):
    if not state.initialized:
        return "NO_INIT"
    home = state.teams.get(home_id)
    if home is None:
        return "NOT_FOUND"
    away = state.teams.get(away_id)
    if away is None:
        return "NOT_FOUND"
    if home_id == away_id:
        return "SELF_MATCH"
    revenue = home.market * 1500 + home.fanbase * 3 + (home_goals + away_goals) * 200
    if home_goals > away_goals:
        revenue += 800
        change_fanbase(home, home.market * 50 + home_goals * 20)
        change_fanbase(away, -away.market * 10)
    elif home_goals == away_goals:
        revenue += 300
        change_fanbase(home, home.market * 10)
        change_fanbase(away, away.market * 10)
    else:
        change_fanbase(home, -home.market * 20)
        change_fanbase(away, away.market * 30 + away_goals * 10)
    home.played += 1
    away.played += 1
    home.gf += home_goals
    home.ga += away_goals
    away.gf += away_goals
    away.ga += home_goals
    state.goals += home_goals + away_goals
    if home_goals > away_goals:
        home.won += 1
        away.lost += 1
        home.points += 3
    elif home_goals == away_goals:
        home.drawn += 1
        away.drawn += 1
        home.points += 1
        away.points += 1
    else:
        home.lost += 1
        away.won += 1
        away.points += 3
    state.matches += 1
    state.revenue += revenue
    state.budget += revenue
    return None


def update_player(state, player_id, rating, salary):
    if not state.initialized:
        return "NO_INIT"
    player = state.players.get(player_id)
    if player is None:
        return "NOT_FOUND"
    delta = salary - player.salary
    if delta > state.budget:
        return "BUDGET"
    next_bill = state.wage_bill - player.salary + salary
    if next_bill > state.wage_cap:
        return "WAGE_CAP"
    state.budget -= delta
    state.wage_bill = next_bill
    player.rating = rating
    player.salary = salary
    return None


def release_player(state, player_id):
    if not state.initialized:
        return "NO_INIT"
    player = state.players.pop(player_id, None)
    if player is None:
        return "NOT_FOUND"
    state.budget += player.salary
    state.wage_bill -= player.salary
    return None


def apply_op(state, op):
    if not op:
        return "ARG"
    if op[0] == "TEAM":
        return create_team(state, op[1], op[2], op[3])
    if op[0] == "SIGN":
        return sign_player(state, op[1], op[2], op[3], op[4], op[5], op[6])
    if op[0] == "MATCH":
        return record_match(state, op[1], op[2], op[3], op[4])
    if op[0] == "UPDATE":
        return update_player(state, op[1], op[2], op[3])
    if op[0] == "RELEASE":
        return release_player(state, op[1])
    return "ARG"
