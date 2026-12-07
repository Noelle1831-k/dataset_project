"""Transactional operation engine for series CRUD and analysis."""

from lexer import (allow_keys, decode_id, decode_int, decode_name,
                   require_keys)
from registry import Registry, create_series
from journal import JournalLog
import metrics
import search

INT_MIN = -1000000
INT_MAX = 1000000


class OperationEngine:
    """Apply validated commands while recording rollback snapshots."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _snapshot(self, operation):
        self.journal.record(operation, self.registry.clone())

    def _register(self, pairs):
        require_keys(pairs, ("id", "name", "baseline", "threshold"))
        ident = decode_id(pairs["id"])
        name = decode_name(pairs["name"])
        baseline = decode_int(pairs["baseline"], INT_MIN, INT_MAX)
        threshold = decode_int(pairs["threshold"], 1, INT_MAX)
        if self.registry.has(ident):
            return ["ERR DUPLICATE"]
        if self.registry.size() >= 100:
            return ["ERR LIMIT"]
        self._snapshot("REGISTER")
        create_series(self.registry, ident, name, baseline, threshold)
        return ["OK REGISTERED " + ident]

    def _add(self, pairs):
        require_keys(pairs, ("id", "value"))
        ident = decode_id(pairs["id"])
        value = decode_int(pairs["value"], INT_MIN, INT_MAX)
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        if len(entity.points) >= 64:
            return ["ERR LIMIT"]
        self._snapshot("ADD")
        entity.add_point(value)
        self.registry.mark_mutation()
        return ["OK APPENDED %s points=%d" % (ident, len(entity.points))]

    def _update(self, pairs):
        allow_keys(pairs, ("id",), ("name", "baseline", "threshold"))
        ident = decode_id(pairs["id"])
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        if set(pairs) == {"id"}:
            return ["ERR BAD_ARG"]
        name = decode_name(pairs["name"]) if "name" in pairs else None
        baseline = decode_int(pairs["baseline"], INT_MIN, INT_MAX) if "baseline" in pairs else None
        threshold = decode_int(pairs["threshold"], 1, INT_MAX) if "threshold" in pairs else None
        self._snapshot("UPDATE")
        if name is not None:
            entity.name = name
        if baseline is not None:
            entity.baseline = baseline
        if threshold is not None:
            entity.threshold = threshold
        entity.revision += 1
        self.registry.mark_mutation()
        return ["OK UPDATED " + ident]

    def _remove(self, pairs):
        require_keys(pairs, ("id",))
        ident = decode_id(pairs["id"])
        if not self.registry.has(ident):
            return ["ERR NOT_FOUND"]
        self._snapshot("REMOVE")
        self.registry.remove(ident)
        return ["OK REMOVED " + ident]

    def _rollback(self, pairs):
        require_keys(pairs, ())
        restored = self.journal.rollback()
        if restored is None:
            return ["ERR EMPTY"]
        operation, snapshot = restored
        self.registry = snapshot
        return ["OK ROLLBACK %s depth=%d" % (operation, self.journal.depth())]

    def _analyze(self, pairs):
        require_keys(pairs, ("id",))
        ident = decode_id(pairs["id"])
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        return [metrics.render_analysis(entity)]

    def _list(self, pairs):
        return search.list_entities(self.registry, pairs)

    def execute(self, command, pairs):
        """Dispatch one parsed command and return protocol output lines."""
        if command == "REGISTER":
            return self._register(pairs)
        if command == "ADD":
            return self._add(pairs)
        if command == "UPDATE":
            return self._update(pairs)
        if command == "REMOVE":
            return self._remove(pairs)
        if command == "ROLLBACK":
            return self._rollback(pairs)
        if command == "ANALYZE":
            return self._analyze(pairs)
        if command == "LIST":
            return self._list(pairs)
        return ["ERR SYNTAX"]
