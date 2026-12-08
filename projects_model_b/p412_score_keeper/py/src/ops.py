"""Stateful register, update and rollback operations with policy guards."""

from domain import (MAX_DELTA, MAX_STEPS, MAX_TICK_STEP, apply_update,
                    make_team)
from lexer import parse_int


class OperationEngine:
    """Command service coordinating repository and journal mutations."""
    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _shape(self, args, required):
        if set(args) != set(required):
            return False
        return all(value != "" for value in args.values())

    def register(self, args):
        """Create a zeroed team or report a deterministic policy error."""
        if not self._shape(args, ("team",)):
            return ["ERR ARG"]
        team = make_team(args["team"])
        if team is None:
            return ["ERR ARG"]
        code = self.repository.add(team)
        if code is not None:
            return ["ERR " + code]
        return ["OK REGISTER team=" + team.team]

    def update(self, args):
        """Apply a score correction and playing-time increment."""
        if not self._shape(args, ("team", "delta", "ticks")):
            return ["ERR ARG"]
        team_id = args["team"]
        if make_team(team_id) is None:
            return ["ERR ARG"]
        delta = parse_int(args["delta"], -MAX_DELTA, MAX_DELTA)
        ticks = parse_int(args["ticks"], 0, MAX_TICK_STEP)
        if delta is None or ticks is None:
            return ["ERR ARG"]
        team = self.repository.get(team_id)
        if team is None:
            return ["ERR NOT_FOUND team=" + team_id]
        if self.journal.capacity_left() <= 0:
            return ["ERR LIMIT"]
        snapshot = self.journal.snapshot(team)
        code = apply_update(team, delta, ticks)
        if code is not None:
            return ["ERR " + code]
        self.journal.append(snapshot)
        return ["OK UPDATE team=" + team_id + " score=" + str(team.score) +
                " ticks=" + str(team.ticks)]

    def rollback(self, args):
        """Replay a requested number of journal snapshots backwards."""
        if not self._shape(args, ("steps",)):
            return ["ERR ARG"]
        steps = parse_int(args["steps"], 0, MAX_STEPS)
        if steps is None:
            return ["ERR ARG"]
        status, count = self.journal.rollback(self.repository, steps)
        if status != "OK":
            return ["ERR EMPTY history=" + str(count)]
        return ["OK ROLLBACK restored=" + str(count) + " history=" +
                str(self.journal.history())]
