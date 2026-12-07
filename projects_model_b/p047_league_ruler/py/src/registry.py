"""Indexed team and contract repository with aggregate counters."""

import copy

from domain import MAX_PLAYERS, MAX_PLAYERS_PER_TEAM, MAX_TEAMS, add_contract
from lexer import fail


class Registry:
    """Stateful indexed store for teams, contracts and match totals."""

    def __init__(self):
        self.teams = {}
        self.contracts = {}
        self.matches = 0
        self.goals = 0

    def team_count(self):
        """Return the number of registered clubs."""
        return len(self.teams)

    def contract_count(self):
        """Return the number of active player contracts."""
        return len(self.contracts)

    def add_team(self, team):
        """Insert a new club after capacity and identity checks."""
        if len(self.teams) >= MAX_TEAMS:
            fail("POLICY", "team capacity")
        if team.team_id in self.teams:
            fail("DUPLICATE", "team id")
        self.teams[team.team_id] = team

    def get_team(self, team_id):
        """Look up one club, returning None when absent."""
        return self.teams.get(team_id, None)

    def add_contract(self, contract):
        """Attach a contract after capacity, identity and budget checks."""
        team = self.get_team(contract.team_id)
        if team is None:
            fail("NOT_FOUND", "team")
        if contract.player_id in self.contracts:
            fail("DUPLICATE", "player id")
        if len(self.contracts) >= MAX_PLAYERS:
            fail("POLICY", "contract capacity")
        if team.players >= MAX_PLAYERS_PER_TEAM:
            fail("POLICY", "roster capacity")
        if contract.salary > team.budget:
            fail("POLICY", "salary exceeds budget")
        add_contract(team, contract)
        self.contracts[contract.player_id] = contract

    def contracts_for_team(self, team_id):
        """Return a club's contracts sorted by player id."""
        rows = [c for c in self.contracts.values() if c.team_id == team_id]
        rows.sort(key=lambda item: item.player_id)
        return rows

    def export_state(self):
        """Return a detached state tuple suitable for journal snapshots."""
        teams = copy.deepcopy(self.teams)
        contracts = copy.deepcopy(self.contracts)
        return (teams, contracts, self.matches, self.goals)

    def restore_state(self, teams, contracts, matches, goals):
        """Replace live state with detached copies of snapshot values."""
        self.teams = copy.deepcopy(teams)
        self.contracts = copy.deepcopy(contracts)
        self.matches = matches
        self.goals = goals
