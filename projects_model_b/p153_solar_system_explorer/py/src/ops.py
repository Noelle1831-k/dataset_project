"""Stateful catalog operations and policy enforcement."""

from domain import ROOT, apply_field, copy_entity, make_entity
from lexer import CliError, parse_int, reject_unknown, require
from metrics import entity_line


class OperationEngine:
    """Mutation and inspection service sharing one registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _check_parent(self, entity, previous_parent=None):
        if entity.kind == "star":
            if entity.parent != ROOT:
                raise CliError("ERR CONSTRAINT")
            return
        if entity.parent == ROOT:
            raise CliError("ERR CONSTRAINT")
        if not self.registry.contains(entity.parent):
            raise CliError("ERR CONSTRAINT")
        if entity.parent == entity.ident:
            raise CliError("ERR CONSTRAINT")
        if previous_parent is not None and entity.parent != previous_parent:
            if self.registry.is_descendant(entity.parent, entity.ident):
                raise CliError("ERR CONSTRAINT")

    def register(self, args):
        """Register one new body after duplicate and parent checks."""
        reject_unknown(args, {"id", "name", "kind", "parent", "orbit_km", "radius_km", "period_days"})
        entity = make_entity(args, 0)
        if self.registry.contains(entity.ident):
            raise CliError("ERR EXISTS")
        self._check_parent(entity)
        self.registry.add(entity)
        self.journal.record_add(entity)
        return "OK REGISTER id=" + entity.ident

    def update(self, args):
        """Replace one mutable field and journal the before/after pair."""
        reject_unknown(args, {"id", "field", "value"})
        ident = require(args, "id")
        field = require(args, "field")
        value = require(args, "value")
        before = self.registry.find(ident)
        if before is None:
            raise CliError("ERR NOT_FOUND")
        after = copy_entity(before)
        apply_field(after, field, value)
        self._check_parent(after, before.parent)
        self.journal.record_update(before, after)
        self.registry.replace(after)
        return "OK UPDATE id=" + ident + " field=" + field + " value=" + value

    def remove(self, args):
        """Remove a leaf body, rejecting parents that still have children."""
        reject_unknown(args, {"id"})
        ident = require(args, "id")
        entity = self.registry.find(ident)
        if entity is None:
            raise CliError("ERR NOT_FOUND")
        if self.registry.child_count(ident) > 0:
            raise CliError("ERR CONSTRAINT")
        self.journal.record_remove(entity)
        self.registry.remove(ident)
        return "OK REMOVE id=" + ident

    def inspect(self, args):
        """Render a full entity view with its live direct-child count."""
        reject_unknown(args, {"id"})
        ident = require(args, "id")
        entity = self.registry.find(ident)
        if entity is None:
            raise CliError("ERR NOT_FOUND")
        return entity_line(entity, self.registry.child_count(ident), "ENTITY")

    def rollback(self, args):
        """Undo a requested number of committed mutations."""
        reject_unknown(args, {"steps"})
        steps = parse_int(require(args, "steps"), 1, 1024)
        if steps > len(self.journal):
            raise CliError("ERR RANGE")
        restored = self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK steps=" + str(steps) + " restored=" + str(restored)
