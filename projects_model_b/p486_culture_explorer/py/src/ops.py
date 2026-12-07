"""Stateful catalog mutations and policy validation."""
from lexer import parse_int, valid_id
from domain import parse_entity, MIN_YEAR, MAX_YEAR, MIN_SCORE, MAX_SCORE

class OperationEngine:
    """Coordinates validation, repository writes, and journal records."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Register one work after complete field validation."""
        if len(args) != 6 or not valid_id(args[0]):
            return "ERR BAD_ARG"
        item = parse_entity(args)
        if item is None:
            return "ERR BAD_ARG"
        if self.registry.get(item.id) is not None:
            return "ERR DUP"
        self.journal.record(self.registry)
        self.registry.add(item)
        return "OK REGISTER " + item.id

    def update(self, args):
        """Update numeric score and year for an existing work."""
        if len(args) != 3 or not valid_id(args[0]):
            return "ERR BAD_ARG"
        item = self.registry.get(args[0])
        if item is None:
            return "ERR NOT_FOUND"
        score = parse_int(args[1], MIN_SCORE, MAX_SCORE)
        year = parse_int(args[2], MIN_YEAR, MAX_YEAR)
        if score is None or year is None:
            return "ERR BAD_ARG"
        self.journal.record(self.registry)
        item.score = score
        item.year = year
        return "OK UPDATE " + item.id

    def remove(self, args):
        """Remove an existing work."""
        if len(args) != 1 or not valid_id(args[0]):
            return "ERR BAD_ARG"
        if self.registry.get(args[0]) is None:
            return "ERR NOT_FOUND"
        self.journal.record(self.registry)
        self.registry.remove(args[0])
        return "OK REMOVE " + args[0]

    def rollback(self, args):
        """Undo a bounded number of recorded mutations."""
        count = parse_int(args[0], 1, 1000) if len(args) == 1 else None
        if count is None:
            return "ERR BAD_ARG"
        if not self.journal.undo(self.registry, count):
            return "ERR EMPTY"
        return "OK ROLLBACK " + str(count)
