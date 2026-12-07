"""Stateful league operations and their policy validation."""

from domain import (
    MAX_GOALS,
    MAX_MATCHES,
    MAX_PLAYERS_PER_TEAM,
    MAX_RATING,
    build_contract,
    build_team,
    match_income,
    outcome,
    record_score,
)
from lexer import ensure_keys, fail, require_ident, require_int


class OperationEngine:
    """Applies register, contract and match commands to one registry."""

    def __init__(self, registry):
        self.registry = registry

    def register(self, params):
        """Create a club and render its canonical acknowledgement."""
        ensure_keys(params, ("id", "name", "budget", "rating"))
        team_id = require_ident(params, "id", 8)
        name = require_ident(params, "name", 12)
        budget = require_int(params, "budget", 1000, 1000000)
        rating = require_int(params, "rating", 0, MAX_RATING)
        team = build_team(team_id, name, budget, rating)
        self.registry.add_team(team)
        return "OK TEAM id={} name={} budget={} rating={}".format(
            team.team_id, team.name, team.budget, team.rating
        )

    def contract(self, params):
        """Sign a player after enforcing roster and financial policy."""
        ensure_keys(params, ("team", "player", "salary", "impact"))
        team_id = require_ident(params, "team", 8)
        player_id = require_ident(params, "player", 8)
        salary = require_int(params, "salary", 0, 100000)
        impact = require_int(params, "impact", 0, 100)
        team = self.registry.get_team(team_id)
        if team is None:
            fail("NOT_FOUND", "team")
        if player_id in self.registry.contracts:
            fail("DUPLICATE", "player")
        if team.players >= MAX_PLAYERS_PER_TEAM:
            fail("POLICY", "roster")
        if salary > team.budget:
            fail("POLICY", "budget")
        contract = build_contract(player_id, team_id, salary, impact)
        self.registry.add_contract(contract)
        return "OK CONTRACT team={} player={} salary={} impact={} budget={} rating={}".format(
            team_id, player_id, salary, impact, team.budget, team.rating
        )

    def play(self, params):
        """Apply an explicit scoreline and its deterministic finances."""
        ensure_keys(params, ("home", "away", "hg", "ag"))
        home_id = require_ident(params, "home", 8)
        away_id = require_ident(params, "away", 8)
        home_goals = require_int(params, "hg", 0, MAX_GOALS)
        away_goals = require_int(params, "ag", 0, MAX_GOALS)
        if home_id == away_id:
            fail("POLICY", "self match")
        home = self.registry.get_team(home_id)
        away = self.registry.get_team(away_id)
        if home is None or away is None:
            fail("NOT_FOUND", "team")
        if self.registry.matches >= MAX_MATCHES:
            fail("POLICY", "match limit")
        result = outcome(home_goals, away_goals)
        home_income, away_income = match_income(home_goals, away_goals, result)
        record_score(home, home_goals, away_goals)
        record_score(away, away_goals, home_goals)
        home.budget += home_income
        away.budget += away_income
        self.registry.matches += 1
        self.registry.goals += home_goals + away_goals
        return "OK MATCH home={} away={} hg={} ag={} result={} budget_home={} budget_away={}".format(
            home_id, away_id, home_goals, away_goals, result, home.budget, away.budget
        )
