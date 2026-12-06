"""Integer-only aggregate calculations for club reports."""

from store import active_roster, team_power, team_points


def total_payroll(roster):
    payroll = 0
    for player in roster:
        payroll += player["salary"]
    return payroll


def rating_list(roster):
    values = []
    for player in roster:
        values.append(player["rating"])
    return values


def average_rating(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_rating(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def maximum_rating(values):
    best = 0
    for value in values:
        if value > best:
            best = value
    return best


def win_percent_bp(team):
    matches = team["wins"] + team["draws"] + team["losses"]
    if matches == 0:
        return 0
    return (team["wins"] * 10000) // matches


def team_stats(state, team):
    roster = active_roster(state, team)
    ratings = rating_list(roster)
    return {
        "players": len(roster),
        "payroll": total_payroll(roster),
        "average": average_rating(ratings),
        "median": median_rating(ratings),
        "maximum": maximum_rating(ratings),
        "goals_for": team["gf"],
        "goals_against": team["ga"],
        "win_bp": win_percent_bp(team),
        "power": team_power(state, team),
        "points": team_points(team),
    }
