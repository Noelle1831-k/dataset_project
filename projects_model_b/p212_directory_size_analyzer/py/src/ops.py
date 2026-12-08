"""Stateful mutation operations, storage policy and pressure thresholds."""

from domain import build_entity, updated_entity
from journal import JOURNAL_STEPS_MAX, JournalLog
from lexer import ParseError, to_id, to_int
from registry import Registry

PRESSURE_WATCH = 1000000000
PRESSURE_CRITICAL = 100000000000


def pressure(total):
    """Classify aggregate bytes into a deterministic storage pressure band."""
    if total >= PRESSURE_CRITICAL:
        return "critical"
    if total >= PRESSURE_WATCH:
        return "watch"
    return "ok"


class OperationEngine:
    """Coordinates the registry and the journal for every mutation."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, pairs):
        ent = build_entity(pairs)
        if self.registry.get(ent.ident) is not None:
            raise ParseError("EXISTS", "duplicate id")
        snap = self.registry.snapshot()
        self.registry.add(ent)
        self.journal.push("REGISTER", snap)
        return ("OK REGISTER id=" + ent.ident + " count="
                + str(self.registry.count()) + " total="
                + str(self.registry.total))

    def update(self, pairs):
        if "id" not in pairs:
            raise ParseError("ARG_REQUIRED", "missing id")
        ident = to_id(pairs["id"])
        base = self.registry.require(ident)
        ent = updated_entity(base, pairs)
        snap = self.registry.snapshot()
        self.registry.replace(ent)
        self.journal.push("UPDATE", snap)
        return ("OK UPDATE id=" + ent.ident + " bytes=" + str(ent.nbytes)
                + " files=" + str(ent.files) + " depth=" + str(ent.depth)
                + " tier=" + ent.tier + " status=" + ent.status)

    def remove(self, pairs):
        if "id" not in pairs:
            raise ParseError("ARG_REQUIRED", "missing id")
        ident = to_id(pairs["id"])
        self.registry.require(ident)
        snap = self.registry.snapshot()
        ent = self.registry.remove(ident)
        self.journal.push("REMOVE", snap)
        return ("OK REMOVE id=" + ent.ident + " removed=" + str(ent.nbytes)
                + " count=" + str(self.registry.count()) + " total="
                + str(self.registry.total))

    def rollback(self, pairs):
        steps = to_int(pairs.get("steps", "1"), "steps", 1, JOURNAL_STEPS_MAX)
        label = self.journal.rollback(self.registry, steps)
        return ("OK ROLLBACK steps=" + str(steps) + " undone=" + label
                + " count=" + str(self.registry.count()) + " total="
                + str(self.registry.total) + " depth="
                + str(self.journal.depth()))
