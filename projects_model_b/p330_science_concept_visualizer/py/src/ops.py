"""Stateful concept operations, validation policy, and rollback orchestration."""
from domain import DomainError, make_concept, normalize_id, with_updates
from lexer import LexError, parse_int, parse_pairs

UPDATE_KEYS = {"field", "difficulty", "depth", "title"}


class OperationEngine:
    """Applies validated mutations to a registry and records undo state."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a concept from a five-token REGISTER command."""
        if len(tokens) != 6:
            raise LexError("ARGS")
        concept = make_concept(
            tokens[1], tokens[2], tokens[3], tokens[4], tokens[5],
            self.registry.allocate_seq(),
        )
        self.registry.add(concept)
        self.journal.record("register", concept.concept_id, None)
        return concept

    def update(self, tokens):
        """Apply one or more key=value changes to an existing concept."""
        if len(tokens) < 3:
            raise LexError("ARGS")
        concept_id = normalize_id(tokens[1])
        current = self.registry.get(concept_id)
        if current is None:
            raise DomainError("NOT_FOUND")
        pairs = parse_pairs(tokens[2:], UPDATE_KEYS)
        if not pairs:
            raise LexError("ARGS")
        updated = with_updates(current, pairs)
        self.registry.put(updated)
        self.journal.record("update", concept_id, current)
        return updated

    def remove(self, tokens):
        """Delete a concept and journal its previous state."""
        if len(tokens) != 2:
            raise LexError("ARGS")
        concept_id = normalize_id(tokens[1])
        current = self.registry.get(concept_id)
        if current is None:
            raise DomainError("NOT_FOUND")
        removed = self.registry.remove(concept_id)
        self.journal.record("remove", concept_id, removed)
        return removed

    def rollback(self, tokens):
        """Restore the prior state for the newest n mutations."""
        if len(tokens) != 2:
            raise LexError("ARGS")
        count = parse_int(tokens[1])
        if count is None or count <= 0 or count > 100000:
            raise LexError("BAD_ARG")
        if self.journal.is_empty():
            raise DomainError("EMPTY")
        if count > self.journal.size():
            raise DomainError("RANGE")
        reverted = 0
        while reverted < count:
            entry = self.journal.pop_last()
            if entry.before is None:
                self.registry.remove(entry.concept_id)
            else:
                self.registry.put(entry.before)
            reverted += 1
        return reverted
