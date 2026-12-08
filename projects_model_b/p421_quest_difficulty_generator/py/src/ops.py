"""Stateful command operations, policy checks, and result formatting."""
from domain import build_quest, revise_quest
from journal import JournalLog
from lexer import LexError, integer_field, parse_id, parse_int, require_keys
from registry import Repository

ATTRIBUTES = ("power", "skill", "time", "tier")


class OperationEngine:
    """Coordinates repository mutations with the rollback journal."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def _quest_attributes(self, fields):
        return {
            "power": integer_field(fields, "power", 0, 999, None),
            "skill": integer_field(fields, "skill", 0, 999, None),
            "time": integer_field(fields, "time", 1, 240, None),
            "tier": integer_field(fields, "tier", 1, 5, None),
        }

    def register(self, fields):
        """Create a quest, rejecting duplicate identifiers."""
        require_keys(fields, ("id",) + ATTRIBUTES)
        if "id" not in fields:
            raise LexError("SYNTAX")
        qid = parse_id(fields["id"])
        values = self._quest_attributes(fields)
        try:
            quest = build_quest(
                qid,
                0 if values["power"] is None else values["power"],
                0 if values["skill"] is None else values["skill"],
                240 if values["time"] is None else values["time"],
                1 if values["tier"] is None else values["tier"],
            )
        except ValueError as exc:
            raise LexError(str(exc)) from None
        if not self.repository.add(quest):
            raise LexError("DUPLICATE")
        self.journal.record_add(qid)
        return [
            f"OK REGISTER id={qid} score={quest.score} grade={quest.grade} "
            f"revision={self.journal.revision()}"
        ]

    def update(self, fields):
        """Modify supplied attributes and recompute the derived score."""
        require_keys(fields, ("id",) + ATTRIBUTES)
        if "id" not in fields:
            raise LexError("SYNTAX")
        qid = parse_id(fields["id"])
        values = self._quest_attributes(fields)
        if all(values[key] is None for key in ATTRIBUTES):
            raise LexError("BAD_ARG")
        prior = self.repository.get(qid)
        if prior is None:
            raise LexError("NOT_FOUND")
        try:
            quest = revise_quest(
                prior,
                values["power"],
                values["skill"],
                values["time"],
                values["tier"],
            )
        except ValueError as exc:
            raise LexError(str(exc)) from None
        self.journal.record_modify(prior)
        self.repository.replace(quest)
        return [
            f"OK UPDATE id={qid} score={quest.score} grade={quest.grade} "
            f"revision={self.journal.revision()}"
        ]

    def remove(self, fields):
        """Delete a quest while recording enough state for restoration."""
        require_keys(fields, ("id",))
        if "id" not in fields:
            raise LexError("SYNTAX")
        qid = parse_id(fields["id"])
        prior = self.repository.remove(qid)
        if prior is None:
            raise LexError("NOT_FOUND")
        self.journal.record_delete(prior)
        return [
            f"OK REMOVE id={qid} remaining={self.repository.count()} "
            f"revision={self.journal.revision()}"
        ]

    def rollback(self, fields):
        """Reverse recent successes and report the effective step count."""
        require_keys(fields, ("steps",))
        steps = integer_field(fields, "steps", 1, 10000, 1)
        restored = self.journal.rollback(steps, self.repository)
        return [
            f"OK ROLLBACK steps={restored} revision={self.journal.revision()} "
            f"restored={restored}"
        ]
