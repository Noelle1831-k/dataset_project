"""Indexed team repository and aggregate counters."""

from domain import MAX_TEAMS


class Repository:
    """Insertion-ordered team map with duplicate and capacity guards."""
    def __init__(self):
        self._teams = {}

    def add(self, team):
        """Insert a validated entity, returning None, LIMIT, or DOMAIN."""
        if team.team in self._teams:
            return "DOMAIN"
        if len(self._teams) >= MAX_TEAMS:
            return "LIMIT"
        self._teams[team.team] = team
        return None

    def get(self, team_id):
        """Look up a team by exact identifier."""
        return self._teams.get(team_id)

    def contains(self, team_id):
        """Fast membership check used by command guards."""
        return team_id in self._teams

    def all_teams(self):
        """Return all rows in deterministic name order."""
        return [self._teams[key] for key in sorted(self._teams)]

    def count(self):
        """Number of currently registered teams."""
        return len(self._teams)

    def updates_total(self):
        """Cumulative successful updates across live entities."""
        total = 0
        for team in self._teams.values():
            total += team.updates
        return total

    def restore(self, snapshot):
        """Restore mutable fields from one journal snapshot."""
        team = self._teams.get(snapshot["team"])
        if team is None:
            return False
        team.score = snapshot["score"]
        team.ticks = snapshot["ticks"]
        team.updates = snapshot["updates"]
        return True
