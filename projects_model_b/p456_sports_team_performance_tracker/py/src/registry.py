"""Indexed team repository with deterministic traversal helpers."""


class Registry:
    """Thin indexed repository; domain objects remain plain dataclasses."""

    def __init__(self):
        self.teams = {}

    def add(self, team):
        self.teams[team.name] = team

    def remove(self, name):
        self.teams.pop(name, None)

    def get(self, name):
        return self.teams.get(name)

    def exists(self, name):
        return name in self.teams

    def count(self):
        return len(self.teams)

    def ordered(self):
        """Stable name ordering used before metric-specific ranking."""
        return sorted(self.teams.values(), key=lambda team: team.name)

    def leagues(self):
        result = {}
        for team in self.teams.values():
            result[team.league] = result.get(team.league, 0) + 1
        return result

    def totals(self):
        total = 0
        for team in self.teams.values():
            total += team.points
        return total
