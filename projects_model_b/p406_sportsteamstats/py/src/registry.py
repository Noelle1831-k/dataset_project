"""Indexed team repository and aggregate counters."""

from domain import Team


class Registry:
    """Owns all teams keyed by their stable identifier."""

    def __init__(self):
        self.teams = {}
        self.games_total = 0

    def add(self, team):
        """Insert a new team, returning False for a duplicate ID."""
        if team.team_id in self.teams:
            return False
        self.teams[team.team_id] = team
        return True

    def get(self, team_id):
        """Look up a team without raising."""
        return self.teams.get(team_id)

    def all_teams(self):
        """Return teams in ascending identifier order."""
        return [self.teams[key] for key in sorted(self.teams)]

    def count(self):
        """Return the number of registered teams."""
        return len(self.teams)

    def clone_team(self, source):
        """Copy a team and every game object for a journal snapshot."""
        copy = Team(source.team_id, source.name, source.next_gid, [])
        for game in source.games:
            copy.games.append(type(game)(game.gid, game.goals, game.assists,
                                         game.shots, game.possession))
        return copy

    def snapshot(self):
        """Return an independent copy of the complete mutable state."""
        return {key: self.clone_team(team) for key, team in self.teams.items()}

    def restore(self, snapshot):
        """Replace state with a previously captured snapshot."""
        self.teams = {key: self.clone_team(team) for key, team in snapshot.items()}
        self.games_total = sum(len(team.games) for team in self.teams.values())

    def recount(self):
        """Recompute the game counter after a mutation."""
        self.games_total = sum(len(team.games) for team in self.teams.values())
        return self.games_total
