"""Stateful mutation commands with validation and canonical responses."""

from domain import make_observation
from lexer import LineError, parse_int

MAX_ROLLBACK = 100


class OperationEngine:
    """Apply create/update/remove/rollback policies to a registry."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _record_args(self, args):
        if len(args) != 4:
            raise LineError("SYNTAX")
        return make_observation(args[0], args[1], args[2], args[3])

    def _add(self, args):
        record = self._record_args(args)
        if self.registry.get(record.oid) is not None:
            raise LineError("DUPLICATE")
        self.journal.capture(self.registry)
        self.registry.add(record)
        return ["OK ADD id=%d group=%s value=%d tag=%s revision=%d" % (
            record.oid, record.group, record.value, record.tag, self.registry.revision
        )]

    def _update(self, args):
        record = self._record_args(args)
        if self.registry.get(record.oid) is None:
            raise LineError("NOT_FOUND")
        self.journal.capture(self.registry)
        self.registry.update(record)
        return ["OK UPDATE id=%d group=%s value=%d tag=%s revision=%d" % (
            record.oid, record.group, record.value, record.tag, self.registry.revision
        )]

    def _remove(self, args):
        if len(args) != 1:
            raise LineError("SYNTAX")
        oid = parse_int(args[0], 1, 1_000_000, "BAD_ID")
        if self.registry.get(oid) is None:
            raise LineError("NOT_FOUND")
        self.journal.capture(self.registry)
        self.registry.remove(oid)
        return ["OK REMOVE id=%d revision=%d" % (oid, self.registry.revision)]

    def _rollback(self, args):
        if len(args) > 1:
            raise LineError("SYNTAX")
        steps = 1
        if args:
            steps = parse_int(args[0], 1, MAX_ROLLBACK, "BAD_ARG")
        restored = self.journal.rollback(self.registry, steps)
        if restored == 0:
            raise LineError("EMPTY_HISTORY")
        return ["OK ROLLBACK restored=%d revision=%d" % (restored, self.registry.revision)]

    def handle(self, command, args):
        """Dispatch one mutation command or raise a protocol error."""
        if command == "ADD":
            return self._add(args)
        if command == "UPDATE":
            return self._update(args)
        if command == "REMOVE":
            return self._remove(args)
        return self._rollback(args)
