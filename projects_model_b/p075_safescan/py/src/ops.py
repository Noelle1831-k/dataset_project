"""Stateful mutation operations with policy guards."""

from domain import (
    MAX_FILES,
    MAX_RISK,
    MAX_SIZE,
    STATUS_INFECTED,
    build_record,
    base_status,
)
from journal import replay
from lexer import parse_id, parse_mode, parse_path, parse_uint

FIELDS = ("size", "risk", "path", "quarantine")
ATTRIBUTES = {"size": "size_kb", "risk": "risk", "path": "path", "quarantine": "quarantine"}


class OperationEngine:
    """Applies REGISTER / UPDATE / REMOVE / ROLLBACK mutations."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def execute(self, verb, args):
        """Route an uppercase mutation verb to its handler."""
        if verb == "REGISTER":
            return self.register(args)
        if verb == "UPDATE":
            return self.update(args)
        if verb == "REMOVE":
            return self.remove(args)
        if verb == "ROLLBACK":
            return self.rollback(args)
        return ["ERR UNKNOWN"]

    def register(self, args):
        """Create a record, journaling the pre-state first."""
        if len(args) != 4:
            return ["ERR SYNTAX"]
        rid = parse_id(args[0])
        path = parse_path(args[1])
        if rid is None or path is None:
            return ["ERR ARG"]
        size_kb = parse_uint(args[2], 1, MAX_SIZE)
        risk = parse_uint(args[3], 0, MAX_RISK)
        if size_kb is None or risk is None:
            return ["ERR BOUNDS"]
        if self.registry.get(rid) is not None:
            return ["ERR DUP"]
        if self.registry.size() >= MAX_FILES:
            return ["ERR LIMIT"]
        record = build_record(rid, path, size_kb, risk)
        self.journal.record(self.registry.snapshot())
        self.registry.insert(record)
        return ["OK REGISTER %s %s" % (rid, record.status())]

    def remove(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        rid = parse_id(args[0])
        if rid is None:
            return ["ERR ARG"]
        if self.registry.get(rid) is None:
            return ["ERR NOTFOUND"]
        self.journal.record(self.registry.snapshot())
        self.registry.remove(rid)
        return ["OK REMOVE %s" % rid]

    def update(self, args):
        if len(args) != 3:
            return ["ERR SYNTAX"]
        rid = parse_id(args[0])
        field = parse_mode(args[1], FIELDS)
        if rid is None or field is None:
            return ["ERR ARG"]
        record = self.registry.get(rid)
        if record is None:
            return ["ERR NOTFOUND"]
        decoded = self._decode(field, args[2])
        if decoded is None:
            return ["ERR BOUNDS" if field in ("size", "risk", "quarantine") else "ERR ARG"]
        value, shown = decoded
        attr = ATTRIBUTES[field]
        if field == "quarantine" and value == 1 and base_status(record.risk) != STATUS_INFECTED:
            return ["ERR QUARANTINE"]
        if getattr(record, attr) == value:
            return ["ERR NOCHANGE"]
        self.journal.record(self.registry.snapshot())
        setattr(record, attr, value)
        return ["OK UPDATE %s %s %s %s" % (rid, field, shown, record.status())]

    def rollback(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        steps = parse_uint(args[0], 1, 32)
        if steps is None:
            return ["ERR BOUNDS"]
        if steps > self.journal.depth():
            return ["ERR JOURNAL"]
        replay(self.registry, self.journal, steps)
        return ["OK ROLLBACK %d restored=%d depth=%d" % (
            steps, self.registry.size(), self.journal.depth())]

    def _decode(self, field, token):
        """Decode an UPDATE value into (stored value, canonical text)."""
        if field == "path":
            path = parse_path(token)
            if path is None:
                return None
            return path, path
        if field == "size":
            size_kb = parse_uint(token, 1, MAX_SIZE)
            return None if size_kb is None else (size_kb, str(size_kb))
        if field == "risk":
            risk = parse_uint(token, 0, MAX_RISK)
            return None if risk is None else (risk, str(risk))
        quarantine = parse_uint(token, 0, 1)
        return None if quarantine is None else (quarantine, str(quarantine))
