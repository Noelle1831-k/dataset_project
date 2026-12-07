"""Stateful catalog operations: registration, patching and removal."""

from domain import (UPDATE_FIELDS, build_entity, decode_field, apply_field)
from lexer import LexError, decode_id, parse_pairs, require

REGISTER_KEYS = ("id", "name", "kind", "ra", "dec", "mag")
UPDATE_KEYS = ("id", "field", "value")


def render_value(value):
    """Render a decoded field payload back into protocol text."""
    if isinstance(value, str):
        return value
    return str(value)


class OperationEngine:
    """Coordinates registry mutation with journal bookkeeping."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Insert one validated entity; duplicates and full catalogs are errors."""
        pairs = require(parse_pairs(tokens, REGISTER_KEYS), REGISTER_KEYS)
        ent = build_entity(pairs)
        if self.registry.get(ent.oid) is not None:
            raise LexError("DUP")
        if self.registry.is_full():
            raise LexError("CAPACITY")
        self.registry.insert(ent)
        self.journal.record_insert(ent.oid)
        return ["OK REGISTER id=%s count=%d" % (ent.oid, self.registry.size())]

    def update(self, tokens):
        """Patch exactly one field of an existing entity."""
        pairs = require(parse_pairs(tokens, UPDATE_KEYS), UPDATE_KEYS)
        oid = decode_id(pairs["id"])
        field = pairs["field"]
        if field not in UPDATE_FIELDS:
            raise LexError("ARG")
        ent = self.registry.get(oid)
        if ent is None:
            raise LexError("NOT_FOUND")
        value = decode_field(field, pairs["value"])
        patched = apply_field(ent, field, value)
        self.journal.record_patch(ent)
        self.registry.replace(patched)
        return ["OK UPDATE id=%s field=%s value=%s"
                % (oid, field, render_value(value))]

    def remove(self, tokens):
        """Delete an entity, journaling the deleted snapshot first."""
        pairs = require(parse_pairs(tokens, ("id",)), ("id",))
        oid = decode_id(pairs["id"])
        ent = self.registry.get(oid)
        if ent is None:
            raise LexError("NOT_FOUND")
        self.journal.record_delete(ent)
        self.registry.drop(oid)
        return ["OK REMOVE id=%s count=%d" % (oid, self.registry.size())]

    def rollback(self, tokens):
        """Replay the last k inverse patches; refuse when the journal is short."""
        return self.journal.rollback(tokens)
