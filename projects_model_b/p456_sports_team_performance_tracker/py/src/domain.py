"""Domain entities, match invariants and integer metric derivations."""

from dataclasses import dataclass, field


RESULT_POINTS = {"W": 3, "D": 1, "L": 0}
METRIC_NAMES = ("points", "goals", "assists", "shots", "matches", "poss_avg", "acc_bp")


@dataclass
class Team:
    name: str
    league: str
    matches: int = 0
    wins: int = 0
    draws: int = 0
    losses: int = 0
    goals: int = 0
    assists: int = 0
    shots: int = 0
    possession_sum: int = 0
    points: int = 0
    last: str = "NONE"
    history: list = field(default_factory=list)


def create_team(name, league):
    return Team(name=name, league=league)


def validate_result(value):
    if value not in RESULT_POINTS:
        return False
    return True


def apply_match(team, goals, assists, shots, possession, result):
    """Mutate aggregate counters; return the previous latest result."""
    old_last = team.last
    team.matches += 1
    team.goals += goals
    team.assists += assists
    team.shots += shots
    team.possession_sum += possession
    team.points += RESULT_POINTS[result]
    if result == "W":
        team.wins += 1
    elif result == "D":
        team.draws += 1
    else:
        team.losses += 1
    team.last = result
    team.history.append(result)
    return old_last


def undo_match(team, goals, assists, shots, possession, result, old_last):
    """Reverse exactly one previously applied match."""
    team.matches -= 1
    team.goals -= goals
    team.assists -= assists
    team.shots -= shots
    team.possession_sum -= possession
    team.points -= RESULT_POINTS[result]
    if result == "W":
        team.wins -= 1
    elif result == "D":
        team.draws -= 1
    else:
        team.losses -= 1
    if team.history:
        team.history.pop()
    team.last = old_last


def metric_value(team, metric):
    if metric == "points":
        return team.points
    if metric == "goals":
        return team.goals
    if metric == "assists":
        return team.assists
    if metric == "shots":
        return team.shots
    if metric == "matches":
        return team.matches
    if metric == "poss_avg":
        return team.possession_sum // team.matches if team.matches else 0
    if metric == "acc_bp":
        return team.goals * 10000 // team.shots if team.shots else 0
    return None
