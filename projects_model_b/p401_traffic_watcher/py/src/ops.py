"""Stateful mutation operations and their validation policy."""
from domain import build_segment, with_observation
from journal import JournalError
from lexer import LexError, ensure_keys, parse_id, parse_int, parse_name
from metrics import action_line

REGISTER_KEYS = {"id", "name", "speed", "flow", "occ"}
UPDATE_KEYS = {"id", "speed", "flow", "occ"}
REMOVE_KEYS = {"id"}
ROLLBACK_KEYS = {"steps"}


class OperationEngine:
    """Coordinates repository validation with journal recording."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, params):
        ensure_keys(params, REGISTER_KEYS)
        segment = build_segment(
            parse_id(params),
            parse_name(params),
            parse_int(params, "speed", required=True, low=0, high=200),
            parse_int(params, "flow", required=True, low=0, high=10000),
            parse_int(params, "occ", required=True, low=0, high=10000),
        )
        try:
            self.registry.add(segment)
        except Exception as exc:
            if getattr(exc, "code", None):
                raise LexError(exc.code) from None
            raise
        self.journal.record("REGISTER", segment)
        return {"ok": True, "lines": [action_line("REGISTER", segment)]}

    def update(self, params):
        ensure_keys(params, UPDATE_KEYS)
        segment_id = parse_id(params)
        old = self.registry.get(segment_id)
        if old is None:
            raise LexError("NOT_FOUND")
        fresh = with_observation(
            old,
            parse_int(params, "speed", required=True, low=0, high=200),
            parse_int(params, "flow", required=True, low=0, high=10000),
            parse_int(params, "occ", required=True, low=0, high=10000),
        )
        self.registry.restore(fresh)
        self.journal.record("UPDATE", old)
        return {"ok": True, "lines": [action_line("UPDATE", fresh)]}

    def remove(self, params):
        ensure_keys(params, REMOVE_KEYS)
        segment_id = parse_id(params)
        old = self.registry.get(segment_id)
        if old is None:
            raise LexError("NOT_FOUND")
        self.registry.remove(segment_id)
        self.journal.record("REMOVE", old)
        return {"ok": True, "lines": ["OK REMOVE id=" + segment_id]}

    def rollback(self, params):
        ensure_keys(params, ROLLBACK_KEYS)
        steps = parse_int(params, "steps", required=True, low=1, high=8)
        try:
            applied, remaining = self.journal.replay(self.registry, steps)
        except JournalError as exc:
            raise LexError(exc.code) from None
        line = ("OK ROLLBACK applied=" + str(applied) +
                " remaining=" + str(remaining))
        return {"ok": True, "lines": [line]}
