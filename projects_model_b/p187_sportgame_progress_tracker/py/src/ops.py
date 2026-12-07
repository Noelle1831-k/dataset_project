"""Stateful mutation operations, policy rules, and rollback undo."""

from dataclasses import dataclass, field

from domain import DomainError, ROLLBACK_MAX, ROLLBACK_MIN
from journal import JournalEntry, JournalLog, REGISTER, LOG, UPDATE, REMOVE
from registry import Repository


@dataclass
class Outcome:
    """Uniform router response: success flag, output lines, stop flag."""

    ok: bool
    lines: list = field(default_factory=list)
    error: str = ""
    stop: bool = False


class OperationEngine:
    """Applies mutations and reverses them through a journal."""

    def __init__(self, repository=None, journal=None):
        self.repository = repository or Repository()
        self.journal = journal or JournalLog()

    def apply_register(self, params):
        """Create a profile and journal the creation."""
        athlete = self.repository.register_profile(params["athlete"], params["sport"])
        self.journal.record(JournalEntry(REGISTER, athlete.athlete_id))
        line = "OK REGISTER athlete={} sport={}".format(athlete.athlete_id, athlete.sport)
        return Outcome(True, [line])

    def apply_log(self, params):
        """Append a performance and journal its identity."""
        record = self.repository.log_performance(
            params["athlete"], params["game"], params["score"], params["minutes"]
        )
        self.journal.record(
            JournalEntry(LOG, params["athlete"], game=record.game,
                         score=record.score, minutes=record.minutes, seq=record.seq)
        )
        line = "OK LOG athlete={} game={} score={} minutes={}".format(
            params["athlete"], record.game, record.score, record.minutes
        )
        return Outcome(True, [line])

    def apply_update(self, params):
        """Replace metrics and journal the prior snapshot."""
        record, old_score, old_minutes = self.repository.update_performance(
            params["athlete"], params["game"], params["score"], params["minutes"]
        )
        self.journal.record(
            JournalEntry(UPDATE, params["athlete"], game=record.game,
                         score=old_score, minutes=old_minutes, seq=record.seq)
        )
        line = "OK UPDATE athlete={} game={} score={} minutes={} prev_score={} prev_minutes={}".format(
            params["athlete"], record.game, record.score, record.minutes,
            old_score, old_minutes
        )
        return Outcome(True, [line])

    def apply_remove(self, params):
        """Delete a record and retain it as an undo snapshot."""
        record = self.repository.remove_performance(params["athlete"], params["game"])
        self.journal.record(
            JournalEntry(REMOVE, params["athlete"], game=record.game,
                         score=record.score, minutes=record.minutes, seq=record.seq)
        )
        line = "OK REMOVE athlete={} game={} score={} minutes={}".format(
            params["athlete"], record.game, record.score, record.minutes
        )
        return Outcome(True, [line])

    def apply_rollback(self, params):
        """Revert the newest N mutations as one all-or-nothing transaction."""
        steps = params["steps"]
        if steps < ROLLBACK_MIN or steps > ROLLBACK_MAX:
            raise DomainError("ARG")
        if self.journal.depth() < steps:
            raise DomainError("EMPTY")
        for _ in range(steps):
            entry = self.journal.pop()
            if entry is None:
                raise DomainError("EMPTY")
            self._undo(entry)
        return Outcome(True, ["OK ROLLBACK steps={} applied={}".format(steps, steps)])

    def _undo(self, entry):
        """Dispatch one inverse mutation."""
        if entry.kind == REGISTER:
            self.repository.drop_athlete(entry.athlete)
        elif entry.kind == LOG:
            self.repository.drop_game(entry.athlete, entry.game)
        elif entry.kind == UPDATE:
            self.repository.restore_values(
                entry.athlete, entry.game, entry.score, entry.minutes, entry.seq
            )
        elif entry.kind == REMOVE:
            from domain import make_performance
            snapshot = make_performance(entry.game, entry.score, entry.minutes, entry.seq)
            self.repository.restore_game(entry.athlete, snapshot)
