"""Stateful register/update/remove/rollback operations and policy checks."""

from lexer import (InputError, bounded, decode_id, decode_int, ensure_known,
                   parse_args, require)
from domain import make_record, risk_score, update_record


REGISTER_KEYS = {"id", "severity", "confidence", "status", "source", "host"}
UPDATE_KEYS = REGISTER_KEYS
REMOVE_KEYS = {"id"}
ROLLBACK_KEYS = {"steps"}


class OperationEngine:
    """Executes mutations against a registry and its undo journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a threat record with a computed risk score."""
        args = parse_args(tokens)
        ensure_known(args, REGISTER_KEYS)
        record = make_record(
            require(args, "id"),
            decode_int(require(args, "severity")),
            decode_int(require(args, "confidence")),
            args.get("status", "OPEN"),
            require(args, "source"),
            require(args, "host"),
        )
        if not self.registry.add(record):
            raise InputError("DUP_ID")
        self.journal.push(record["id"], None)
        return "OK REGISTER id={} risk={} status={} total={}".format(
            record["id"], risk_score(record), record["status"], self.registry.size()
        )

    def update(self, tokens):
        """Apply a validated partial update to one existing record."""
        args = parse_args(tokens)
        ensure_known(args, UPDATE_KEYS)
        record_id = decode_id(require(args, "id"))
        record = self.registry.get(record_id)
        if record is None:
            raise InputError("NOT_FOUND")
        changes = {key: value for key, value in args.items() if key != "id"}
        if not changes:
            raise InputError("BAD_ARG")
        updated = update_record(record, changes)
        self.journal.push(record_id, record)
        self.registry.put(updated)
        return "OK UPDATE id={} risk={} status={} total={}".format(
            record_id, risk_score(updated), updated["status"], self.registry.size()
        )

    def remove(self, tokens):
        """Delete one record and retain its before-image for rollback."""
        args = parse_args(tokens)
        ensure_known(args, REMOVE_KEYS)
        record_id = decode_id(require(args, "id"))
        record = self.registry.get(record_id)
        if record is None:
            raise InputError("NOT_FOUND")
        self.journal.push(record_id, record)
        self.registry.delete(record_id)
        return "OK REMOVE id={} total={}".format(record_id, self.registry.size())

    def rollback(self, tokens):
        """Undo a bounded number of the latest mutations."""
        args = parse_args(tokens)
        ensure_known(args, ROLLBACK_KEYS)
        steps = bounded(decode_int(args.get("steps", "1")), 1, 100)
        if self.journal.is_empty() or steps > self.journal.size():
            raise InputError("EMPTY")
        self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK steps={} total={}".format(steps, self.registry.size())
