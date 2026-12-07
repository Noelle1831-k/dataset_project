"""Stateful shape commands built on the registry and journal."""
from domain import build_shape, merge_shape
from journal import JournalLog
from lexer import LexError, ensure_keys, read_id, read_int
from registry import Registry


class OperationEngine:
    """Coordinates mutations so every successful change is journaled."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def define(self, pairs):
        """Create one shape and commit a new revision."""
        shape = build_shape(pairs)
        self.registry.add(shape)
        revision = self.journal.record(self.registry, "DEFINE")
        return "OK DEFINE id={} area={} revision={}".format(
            shape.id, shape.area(), revision)

    def update(self, pairs):
        """Patch an existing shape and commit a new revision."""
        ensure_keys(pairs, {"id", "kind", "x", "y", "w", "h", "layer", "tint"})
        ident = read_id(pairs)
        current = self.registry.get(ident)
        if current is None:
            raise LexError("NOT_FOUND")
        updated = merge_shape(current, pairs)
        self.registry.replace(updated)
        revision = self.journal.record(self.registry, "UPDATE")
        return "OK UPDATE id={} area={} revision={}".format(
            updated.id, updated.area(), revision)

    def remove(self, pairs):
        """Remove a shape and preserve the deletion in history."""
        ensure_keys(pairs, {"id"})
        ident = read_id(pairs)
        self.registry.remove(ident)
        revision = self.journal.record(self.registry, "REMOVE")
        return "OK REMOVE id={} revision={}".format(ident, revision)

    def rollback(self, pairs):
        """Restore a prior snapshot by relative step count."""
        ensure_keys(pairs, {"steps"})
        steps = read_int(pairs, "steps", required=True, low=1, high=10000)
        revision = self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK revision={} shapes={}".format(
            revision, self.registry.count())
