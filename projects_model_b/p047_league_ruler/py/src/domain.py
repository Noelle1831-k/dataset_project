"""League entities, bounds and deterministic rule calculations."""

from dataclasses import dataclass
from typing import Tuple

MAX_TEAMS = 24
MAX_PLAYERS_PER_TEAM = 8
MAX_PLAYERS = 192
MAX_RATING = 1000
MAX_GOALS = 30
MAX_MATCHES = 800
MAX_STEPS = 500

WIN_POINTS = 3
DRAW_POINTS = 1


@dataclass
class Team:
    """A league club with immutable identity and mutable season statistics."""

    team_id: str
    name: str
    budget: int
    rating: int
    played: int = 0
    wins: int = 0
    draws: int = 0
    losses: int = 0
    goals_for: int = 0
    goals_against: int = 0
    points: int = 0
    payroll: int = 0
    players: int = 0

    def goal_diff(self):
        """Return goals scored minus goals conceded."""
        return self.goals_for - self.goals_against


@dataclass
class Contract:
    """A player contract belonging to exactly one club."""

    player_id: str
    team_id: str
    salary: int
    impact: int


def build_team(team_id, name, budget, rating):
    """Build a team after all parser-level bounds were enforced."""
    return Team(team_id=team_id, name=name, budget=budget, rating=rating)


def build_contract(player_id, team_id, salary, impact):
    """Build a contract with non-negative financial fields."""
    return Contract(player_id=player_id, team_id=team_id, salary=salary, impact=impact)


def outcome(home_goals, away_goals):
    """Return HOME, AWAY or DRAW for an explicit scoreline."""
    if home_goals > away_goals:
        return "HOME"
    if away_goals > home_goals:
        return "AWAY"
    return "DRAW"


def match_income(home_goals, away_goals, result):
    """Compute integer gate and prize income for both clubs."""
    total = home_goals + away_goals
    home_prize = 2000 if result == "HOME" else (1000 if result == "DRAW" else 0)
    away_prize = 2000 if result == "AWAY" else (1000 if result == "DRAW" else 0)
    return (500 + total * 100 + home_prize, 300 + total * 50 + away_prize)


def record_score(team, goals_for, goals_against):
    """Update one team's standings from a completed match."""
    team.played += 1
    team.goals_for += goals_for
    team.goals_against += goals_against
    if goals_for > goals_against:
        team.wins += 1
        team.points += WIN_POINTS
    elif goals_for == goals_against:
        team.draws += 1
        team.points += DRAW_POINTS
    else:
        team.losses += 1


def add_contract(team, contract):
    """Apply a validated contract to its club."""
    team.budget -= contract.salary
    team.payroll += contract.salary
    team.players += 1
    team.rating = min(MAX_RATING, team.rating + contract.impact)


def score_tuple(team):
    """Return the deterministic ranking tuple for a club."""
    return (-team.points, -team.goal_diff(), -team.goals_for, team.team_id)
