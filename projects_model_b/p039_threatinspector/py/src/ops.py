"""Stateful mutation commands, policy checks, and triage output."""

from lexer import LexError, require_keys, optional_int
from domain import (
    KINDS, VERDICTS, build_record, copy_record, normalize_enum,
    risk_band, action_for, valid_id,
)
from registry import Registry
from journal import Journal


class OperationEngine:
    """Coordinates the repository with its rollback journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def _enum(self, raw, allowed, code):
        try:
            return normalize_enum(raw, allowed, code)
        except ValueError as exc:
            raise LexError(str(exc)) from exc

    def _snapshot(self):
        self.journal.capture(self.registry.snapshot())

    def register(self, args):
        """Create a validated record and emit its triage line."""
        require_keys(args, {"id", "name", "kind", "score", "verdict"},
                     ("id", "name", "kind", "score"))
        if not valid_id(args["id"]):
            raise LexError("ID")
        kind = self._enum(args["kind"], KINDS, "KIND")
        score = optional_int(args, "score", 0)
        if score < 0 or score > 10000:
            raise LexError("SCORE")
        verdict = "CLEAN"
        if "verdict" in args:
            verdict = self._enum(args["verdict"], VERDICTS, "VERDICT")
        try:
            record = build_record(args["id"], args["name"], kind, score, verdict)
            if self.registry.contains(record.id):
                raise LexError("DUPLICATE")
            if len(self.registry) >= 1000:
                raise LexError("CAPACITY")
            self._snapshot()
            self.registry.insert(record)
        except ValueError as exc:
            raise LexError(str(exc)) from exc
        return ["OK REGISTERED id=%s kind=%s score=%d verdict=%s band=%s action=%s"
                % (record.id, record.kind, record.score, record.verdict,
                   risk_band(record.score), action_for(record.verdict))]

    def update(self, args):
        """Mutate one record's score or verdict."""
        require_keys(args, {"id", "score", "verdict"}, ("id",))
        if "score" not in args and "verdict" not in args:
            raise LexError("ARGS")
        if not valid_id(args["id"]):
            raise LexError("ID")
        current = self.registry.get(args["id"])
        if current is None:
            raise LexError("NOT_FOUND")
        score = optional_int(args, "score", current.score)
        if score < 0 or score > 10000:
            raise LexError("SCORE")
        verdict = current.verdict
        if "verdict" in args:
            verdict = self._enum(args["verdict"], VERDICTS, "VERDICT")
        record = copy_record(current)
        record.score = score
        record.verdict = verdict
        self._snapshot()
        self.registry.replace(record)
        return ["OK UPDATED id=%s score=%d verdict=%s band=%s action=%s"
                % (record.id, record.score, record.verdict,
                   risk_band(record.score), action_for(record.verdict))]

    def remove(self, args):
        """Delete a record while preserving undo history."""
        require_keys(args, {"id"}, ("id",))
        if not valid_id(args["id"]):
            raise LexError("ID")
        current = self.registry.get(args["id"])
        if current is None:
            raise LexError("NOT_FOUND")
        self._snapshot()
        self.registry.remove(current.id)
        return ["OK REMOVED id=%s" % current.id]

    def rollback(self, args):
        """Undo a batch of recent successful mutations."""
        require_keys(args, {"n"}, ())
        steps = optional_int(args, "n", 1)
        if steps < 1 or steps > 100:
            raise LexError("RANGE")
        actual = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d restored=%d" % (steps, actual)]
