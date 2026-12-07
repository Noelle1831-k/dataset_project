"""Stateful catalog operations and journal integration."""
from domain import apply_fields, make_object
from lexer import ParseError, split_pair


class OperationEngine:
    """Coordinates validation, repository mutation and undo capture."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a record from six positional fields."""
        if len(tokens) != 6:
            raise ParseError("SYNTAX")
        obj = make_object(*tokens)
        if self.registry.contains(obj.id):
            raise ParseError("EXISTS")
        if self.registry.count() >= 128:
            raise ParseError("CAPACITY")
        self.journal.push(self.registry.snapshot())
        self.registry.add(obj)
        return obj.id

    def update(self, tokens):
        """Apply an atomic set of field assignments."""
        if len(tokens) < 2:
            raise ParseError("SYNTAX")
        ident = tokens[0]
        current = self.registry.get(ident)
        changes = [split_pair(token) for token in tokens[1:]]
        updated = apply_fields(current, changes)
        self.journal.push(self.registry.snapshot())
        self.registry.replace(updated)
        return updated.id

    def remove(self, tokens):
        """Delete a record and preserve an undo point."""
        if len(tokens) != 1:
            raise ParseError("SYNTAX")
        ident = tokens[0]
        self.registry.get(ident)
        self.journal.push(self.registry.snapshot())
        self.registry.remove(ident)
        return ident

    def rollback(self, steps):
        """Restore a prior snapshot and report the number of steps."""
        snapshot = self.journal.rollback(steps)
        if snapshot is not None:
            self.registry.restore(snapshot)
        return steps
