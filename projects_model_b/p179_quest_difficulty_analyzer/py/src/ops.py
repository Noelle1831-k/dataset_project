"""Stateful quest operations, policy gates and alert decisions."""

from typing import List, Optional, Tuple

from domain import Quest, build_quest
from journal import JournalLog, REGISTER, REMOVE, UPDATE
from lexer import bounded_int, is_identifier
from registry import Registry

Outcome = Tuple[str, Optional[object]]


class OperationEngine:
    """Coordinates validated commands, repository changes and history."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, fields: List[str]) -> Outcome:
        """Create a quest after validating identity, ranges and uniqueness."""
        if len(fields) != 6:
            return "SYNTAX", None
        qid, base_raw, enemy_raw, skills_raw, minutes_raw, risk_raw = fields
        if not is_identifier(qid):
            return "ID", None
        values = [bounded_int(base_raw, 1, 100), bounded_int(enemy_raw, 0, 1000),
                  bounded_int(skills_raw, 0, 10), bounded_int(minutes_raw, 1, 1440),
                  bounded_int(risk_raw, 0, 100)]
        if any(value is None for value in values):
            return "ARG", None
        if self.registry.contains(qid):
            return "DUPLICATE", None
        quest, valid = build_quest(qid, values[0], values[1], values[2],
                                   values[3], values[4])
        if not valid or quest is None:
            return "ARG", None
        self.registry.put(quest)
        self.journal.record(REGISTER, None, quest)
        return "OK", quest

    def update(self, fields: List[str]) -> Outcome:
        """Replace dynamic parameters of an existing quest, preserving base and risk."""
        if len(fields) != 4:
            return "SYNTAX", None
        qid = fields[0]
        if not is_identifier(qid):
            return "ID", None
        values = [bounded_int(fields[1], 0, 1000), bounded_int(fields[2], 0, 10),
                  bounded_int(fields[3], 1, 1440)]
        if any(value is None for value in values):
            return "ARG", None
        current = self.registry.get(qid)
        if current is None:
            return "NOT_FOUND", None
        updated = current.with_dynamic(values[0], values[1], values[2])
        self.registry.put(updated)
        self.journal.record(UPDATE, current, updated)
        return "OK", updated

    def remove(self, fields: List[str]) -> Outcome:
        """Delete an existing quest while retaining its final snapshot."""
        if len(fields) != 1:
            return "SYNTAX", None
        qid = fields[0]
        if not is_identifier(qid):
            return "ID", None
        current = self.registry.get(qid)
        if current is None:
            return "NOT_FOUND", None
        self.registry.delete(qid)
        self.journal.record(REMOVE, current, None)
        return "OK", current

    def evaluate(self, fields: List[str]) -> Outcome:
        """Score a quest and apply the readiness/alert policy."""
        if len(fields) != 1:
            return "SYNTAX", None
        qid = fields[0]
        if not is_identifier(qid):
            return "ID", None
        quest = self.registry.get(qid)
        if quest is None:
            return "NOT_FOUND", None
        alert = quest.score() >= 4500
        return "OK", (quest, alert)

    def rollback(self, fields: List[str]) -> Outcome:
        """Undo a requested number of recent mutations, all-or-nothing."""
        if len(fields) != 1:
            return "SYNTAX", None
        step = bounded_int(fields[0], 1, 64)
        if step is None:
            return "ARG", None
        if step > self.journal.available():
            return "NO_HISTORY", None
        for _ in range(step):
            self.journal.undo_last(self.registry)
        return "OK", step
