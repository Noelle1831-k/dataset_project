"""Stateful team operations, validation policy, and journaled mutations."""

from domain import GOALS_MAX, ASSISTS_MAX, SHOTS_MAX, POSSESSION_MAX, new_game, new_team
from lexer import (LexError, parse_id_text, parse_int, parse_name_text,
                   validate_keys)
from registry import Registry
from journal import JournalLog

MUTATION_FIELDS = {"goals": (0, GOALS_MAX), "assists": (0, ASSISTS_MAX),
                   "shots": (0, SHOTS_MAX), "possession": (0, POSSESSION_MAX)}


class OperationEngine:
    """Apply validated commands and capture rollback points."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _snapshot(self):
        return self.registry.snapshot()

    def register(self, pairs):
        """Create a team and return its success line."""
        validate_keys(pairs, ("id", "name"))
        team_id = parse_id_text(pairs["id"])
        name = parse_name_text(pairs["name"])
        if self.registry.get(team_id) is not None:
            raise LexError("DUP")
        before = self._snapshot()
        self.registry.add(new_team(team_id, name))
        self.journal.capture(before)
        return ["OK REGISTER id=" + team_id]

    def record(self, pairs):
        """Append a game after all field and invariant checks."""
        validate_keys(pairs, ("team", "goals", "assists", "shots", "possession"))
        team = self._team(pairs["team"])
        goals = parse_int(pairs["goals"], 0, GOALS_MAX)
        assists = parse_int(pairs["assists"], 0, ASSISTS_MAX)
        shots = parse_int(pairs["shots"], 0, SHOTS_MAX)
        possession = parse_int(pairs["possession"], 0, POSSESSION_MAX)
        if goals > shots:
            raise LexError("CONFLICT")
        before = self._snapshot()
        gid = team.next_gid
        team.games.append(new_game(gid, goals, assists, shots, possession))
        team.next_gid += 1
        self.registry.recount()
        self.journal.capture(before)
        return ["OK RECORD team=" + team.team_id + " game=" + str(gid)]

    def update(self, pairs):
        """Change one game field and revalidate the whole record."""
        validate_keys(pairs, ("team", "game", "field", "value"))
        team = self._team(pairs["team"])
        game = self._game(team, parse_int(pairs["game"], 1, 1000000))
        field = pairs["field"]
        if field not in MUTATION_FIELDS:
            raise LexError("ARG")
        low, high = MUTATION_FIELDS[field][0], MUTATION_FIELDS[field][1]
        value = parse_int(pairs["value"], low, high)
        candidate = type(game)(game.gid, game.goals, game.assists, game.shots,
                               game.possession)
        if field == "goals":
            candidate.goals = value
        elif field == "assists":
            candidate.assists = value
        elif field == "shots":
            candidate.shots = value
        else:
            candidate.possession = value
        if candidate.goals > candidate.shots:
            raise LexError("CONFLICT")
        before = self._snapshot()
        game.goals, game.assists = candidate.goals, candidate.assists
        game.shots, game.possession = candidate.shots, candidate.possession
        self.journal.capture(before)
        return ["OK UPDATE team=" + team.team_id + " game=" + str(game.gid) +
                " field=" + field]

    def remove(self, pairs):
        """Delete a game while preserving its ID sequence."""
        validate_keys(pairs, ("team", "game"))
        team = self._team(pairs["team"])
        gid = parse_int(pairs["game"], 1, 1000000)
        game = self._game(team, gid)
        before = self._snapshot()
        team.games.remove(game)
        self.registry.recount()
        self.journal.capture(before)
        return ["OK REMOVE team=" + team.team_id + " game=" + str(gid)]

    def rollback(self, pairs):
        """Restore the pre-snapshot of the requested suffix."""
        validate_keys(pairs, ("steps",))
        steps = parse_int(pairs["steps"], 1, 1000000)
        if not self.journal.can_rollback(steps):
            raise LexError("EMPTY")
        snapshot = self.journal.unwind(steps)
        self.registry.restore(snapshot)
        return ["OK ROLLBACK steps=" + str(steps) + " teams=" +
                str(self.registry.count())]

    def _team(self, raw):
        team_id = parse_id_text(raw)
        team = self.registry.get(team_id)
        if team is None:
            raise LexError("NOT_FOUND")
        return team

    @staticmethod
    def _game(team, gid):
        game = team.find_game(gid)
        if game is None:
            raise LexError("NOT_FOUND")
        return game
