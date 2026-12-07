"""Stateful command operations and the SecurityShield policy engine."""
from __future__ import annotations

from domain import (
    QUARANTINE_RISK, build_device, validate_id, validate_kind,
    validate_score, validate_status,
)
from journal import JournalLog
from lexer import CommandError, decode_int
from registry import Repository


class OperationEngine:
    """Mutating commands; every success is preceded by a journal snapshot."""

    def __init__(self, repository: Repository, journal: JournalLog) -> None:
        self.repository = repository
        self.journal = journal

    def register(self, tokens: list[str]) -> None:
        if len(tokens) != 4:
            raise CommandError("SYNTAX")
        identifier = validate_id(tokens[1])
        kind = validate_kind(tokens[2])
        score = validate_score(tokens[3])
        if self.repository.contains(identifier):
            raise CommandError("EXISTS")
        self.journal.record("register", identifier, None)
        self.repository.add(build_device(identifier, kind, score))
        print(f"OK REGISTER id={identifier} kind={kind} score={score} status=active")

    def update(self, tokens: list[str]) -> None:
        if len(tokens) != 4:
            raise CommandError("SYNTAX")
        identifier = validate_id(tokens[1])
        score = validate_score(tokens[2])
        status = validate_status(tokens[3])
        device = self.repository.get(identifier)
        if device is None:
            raise CommandError("NOT_FOUND")
        self.journal.record("update", identifier, device.snapshot())
        device.score = score
        device.status = status
        self.repository.replace(device)
        print(f"OK UPDATE id={identifier} score={score} status={status}")

    def remove(self, tokens: list[str]) -> None:
        if len(tokens) != 2:
            raise CommandError("SYNTAX")
        identifier = validate_id(tokens[1])
        device = self.repository.get(identifier)
        if device is None:
            raise CommandError("NOT_FOUND")
        self.journal.record("remove", identifier, device.snapshot())
        self.repository.remove(identifier)
        print(f"OK REMOVE id={identifier} remaining={self.repository.size()}")

    def scan(self, tokens: list[str]) -> None:
        if len(tokens) != 3:
            raise CommandError("SYNTAX")
        identifier = validate_id(tokens[1])
        severity = decode_int(tokens[2], 1, 5, "BAD_SEVERITY")
        device = self.repository.get(identifier)
        if device is None:
            raise CommandError("NOT_FOUND")
        self.journal.record("scan", identifier, device.snapshot())
        device.risk += severity * 10
        device.scans += 1
        quarantined = False
        if device.status == "active" and device.risk >= QUARANTINE_RISK:
            device.status = "quarantined"
            quarantined = True
        self.repository.replace(device)
        alert = 1 if severity >= 4 or quarantined else 0
        print(f"OK SCAN id={identifier} severity={severity} risk={device.risk} "
              f"status={device.status} alert={alert}")

    def rollback(self, tokens: list[str]) -> None:
        if len(tokens) != 2:
            raise CommandError("SYNTAX")
        steps = decode_int(tokens[1], 1, 1000, "BAD_ARG")
        if steps > self.journal.size():
            raise CommandError("EMPTY")
        for _ in range(steps):
            entry = self.journal.pop()
            if entry is None:
                raise CommandError("EMPTY")
            if entry.op == "register":
                self.repository.remove(entry.identifier)
            elif entry.previous is not None:
                self.repository.restore(entry.previous)
        print(f"OK ROLLBACK steps={steps} remaining={self.journal.size()} "
              f"devices={self.repository.size()}")
