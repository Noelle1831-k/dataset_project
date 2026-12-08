"""Stateful collection operations, policy checks, and rollback execution."""
from __future__ import annotations

from domain import apply_field, build_card
from journal import JournalLog
from lexer import LexError, decode_int
from registry import Repository


class OperationEngine:
    """Owns mutation sequencing, tick progression, and undo semantics."""

    def __init__(self, repository: Repository, journal: JournalLog) -> None:
        self.repository = repository
        self.journal = journal
        self.tick = 0

    def register(self, args: list[str]) -> list[str]:
        """Add a validated card and journal the inverse removal."""
        card = build_card(args)
        self.repository.add(card)
        self.journal.record("register", card.card_id)
        self.tick += 1
        return [f"OK REGISTER id={card.card_id} tick={self.tick}"]

    def update(self, args: list[str]) -> list[str]:
        """Apply one field change while retaining the previous card."""
        if len(args) != 3:
            raise LexError("SYNTAX")
        card = self.repository.require(args[0])
        changed = apply_field(card, args[1], args[2])
        self.repository.replace(changed)
        self.journal.record("update", card.card_id, card)
        self.tick += 1
        return [f"OK UPDATE id={card.card_id} tick={self.tick}"]

    def remove(self, args: list[str]) -> list[str]:
        """Remove a card and keep its complete record for replay."""
        if len(args) != 1:
            raise LexError("SYNTAX")
        removed = self.repository.remove(args[0])
        self.journal.record("remove", removed.card_id, removed)
        self.tick += 1
        return [f"OK REMOVE id={removed.card_id} tick={self.tick}"]

    def rollback(self, args: list[str]) -> list[str]:
        """Reverse a bounded suffix of successful mutations."""
        if len(args) != 1:
            raise LexError("SYNTAX")
        steps = decode_int(args[0], 1, 100000)
        if self.journal.depth() == 0:
            raise LexError("EMPTY")
        if steps > self.journal.depth():
            raise LexError("STATE")
        for entry in self.journal.replay(steps):
            self._undo(entry)
        self.tick = max(0, self.tick - steps)
        return [f"OK ROLLBACK steps={steps} tick={self.tick}"]

    def _undo(self, entry) -> None:
        """Apply one inverse journal patch."""
        if entry.kind == "register":
            self.repository.remove(entry.card_id)
        elif entry.kind == "update" and entry.card is not None:
            self.repository.replace(entry.card)
        elif entry.kind == "remove" and entry.card is not None:
            self.repository.add(entry.card)
        else:
            raise LexError("STATE")
