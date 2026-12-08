"""Stateful command operations and mutation policy."""
from typing import Dict

from domain import DomainError, apply_changes, build_trip
from journal import JournalLog
from lexer import LexError, parse_int, parse_token
from registry import Repository

class OperationEngine:
    """Coordinates repository mutations with the rollback journal."""

    def __init__(self, repo: Repository, journal: JournalLog) -> None:
        self.repo = repo
        self.journal = journal

    def register(self, pairs: Dict[str, str]) -> str:
        trip = build_trip(pairs)
        if self.repo.contains(trip.id):
            raise DomainError("ERR DUP_ID")
        self.journal.record(self.repo.snapshot())
        self.repo.add(trip)
        return trip.id

    def update(self, pairs: Dict[str, str]) -> str:
        try:
            trip_id = parse_token(pairs["id"])
        except KeyError:
            raise LexError("ERR BAD_ARG") from None
        current = self.repo.get(trip_id)
        changed = apply_changes(current, pairs)
        self.journal.record(self.repo.snapshot())
        self.repo.replace(changed)
        return trip_id

    def remove(self, pairs: Dict[str, str]) -> str:
        try:
            trip_id = parse_token(pairs["id"])
        except KeyError:
            raise LexError("ERR BAD_ARG") from None
        self.repo.get(trip_id)
        self.journal.record(self.repo.snapshot())
        self.repo.remove(trip_id)
        return trip_id

    def rollback(self, pairs: Dict[str, str]) -> int:
        try:
            steps = parse_int(pairs["steps"], 1, 500)
        except KeyError:
            raise LexError("ERR BAD_ARG") from None
        try:
            state = self.journal.rollback(steps)
        except ValueError:
            raise DomainError("ERR BAD_ROLLBACK") from None
        self.repo.restore(state)
        return steps
