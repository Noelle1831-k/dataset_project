"""Stateful trend operations and undo policy."""

from domain import TRACK_FIELDS, UPDATE_FIELDS, change_trend, make_trend
from journal import JournalLog
from lexer import parse_int, parse_pairs


class OperationEngine:
    """Apply mutations transactionally against a registry and journal."""

    def __init__(self, registry, journal=None):
        self.registry = registry
        self.journal = journal if journal is not None else JournalLog()

    def track(self, tokens):
        """TRACK a fresh entity; reject unknown, duplicate or full states."""
        pairs, err = parse_pairs(tokens, TRACK_FIELDS)
        if err:
            return ["ERR " + err]
        entity, err = make_trend(pairs)
        if err:
            return ["ERR " + err]
        err = self.registry.add(entity)
        if err:
            return ["ERR " + err]
        self.journal.record_add(entity.id)
        return ["OK TRACKED id=" + entity.id + " score=" + str(entity.score())]

    def update(self, tokens):
        """UPDATE selected fields while preserving a rollback snapshot."""
        pairs, err = parse_pairs(tokens, UPDATE_FIELDS)
        if err:
            return ["ERR " + err]
        if "id" not in pairs:
            return ["ERR ARG"]
        ident = pairs["id"]
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        if len(pairs) == 1:
            return ["ERR ARG"]
        revised, err = change_trend(entity, pairs)
        if err:
            return ["ERR " + err]
        self.journal.record_before(entity)
        self.registry.put(revised)
        return ["OK UPDATED id=" + ident + " score=" + str(revised.score())]

    def remove(self, tokens):
        """REMOVE one entity after recording its complete prior state."""
        pairs, err = parse_pairs(tokens, {"id"})
        if err:
            return ["ERR " + err]
        if "id" not in pairs:
            return ["ERR ARG"]
        entity = self.registry.remove(pairs["id"])
        if entity is None:
            return ["ERR NOT_FOUND"]
        self.journal.record_before(entity)
        return ["OK REMOVED id=" + entity.id]

    def rollback(self, tokens):
        """ROLLBACK a bounded number of recent mutations."""
        pairs, err = parse_pairs(tokens, {"steps"})
        if err:
            return ["ERR " + err]
        steps = 1
        if "steps" in pairs:
            steps, err = parse_int(pairs["steps"], 1, 50)
            if err:
                return ["ERR " + err]
        if self.journal.size() == 0:
            return ["ERR EMPTY"]
        applied = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK applied=" + str(applied) + " size=" + str(self.registry.count())]
