"""Indexed repository for teams and globally unique athletes."""
import copy


class Registry:
    """Authoritative in-memory state with cheap id lookups."""
    def __init__(self):
        self.teams = {}
        self.athletes = {}

    def team(self, team_id):
        """Look up a team or return None."""
        return self.teams.get(team_id)

    def athlete(self, athlete_id):
        """Look up an athlete or return None."""
        return self.athletes.get(athlete_id)

    def add_team(self, team):
        """Insert a pre-validated team record."""
        self.teams[team["id"]] = team

    def add_athlete(self, athlete):
        """Insert an athlete and attach it to its team roster."""
        self.athletes[athlete["id"]] = athlete
        self.teams[athlete["team"]]["roster"].append(athlete["id"])

    def roster(self, team):
        """Resolve roster ids into athlete records in signing order."""
        return [self.athletes[player_id] for player_id in team["roster"]]

    def all_teams(self):
        """Return every team in deterministic id order."""
        return [self.teams[key] for key in sorted(self.teams)]

    def all_athletes(self):
        """Return every athlete in deterministic id order."""
        return [self.athletes[key] for key in sorted(self.athletes)]

    def snapshot(self):
        """Create an isolated deep copy suitable for journal replay."""
        return {"teams": copy.deepcopy(self.teams),
                "athletes": copy.deepcopy(self.athletes)}

    def restore(self, snapshot):
        """Replace state with a previously recorded snapshot."""
        self.teams = copy.deepcopy(snapshot["teams"])
        self.athletes = copy.deepcopy(snapshot["athletes"])
