"""Stateful mutation policy, validation and journal wiring."""

from domain import build_entity, same_entity, strength, with_changes
from lexer import LexError, parse_direction, parse_int, parse_pair
from journal import JournalLog


UPDATE_KEYS = ("color", "opacity", "position", "direction")


def alert_tag(entity):
    """Classify a stop with a deterministic visual policy tag."""
    if entity.opacity == 0:
        return "TRANSPARENT"
    if entity.opacity == 10000:
        return "OPAQUE"
    if entity.position == 0:
        return "LEADING"
    if entity.position == 10000:
        return "TRAILING"
    return "NORMAL"


def parse_changes(tokens):
    """Decode UPDATE key=value pairs with duplicate and range checks."""
    if not tokens:
        raise LexError("NO_CHANGES")
    changes = {}
    for token in tokens:
        key, value = parse_pair(token)
        if key not in UPDATE_KEYS:
            raise LexError("BAD_KEY")
        if key in changes:
            raise LexError("DUP_KEY")
        if key == "color":
            changes[key] = value
        elif key == "direction":
            changes[key] = parse_direction(value)
        else:
            changes[key] = parse_int(value, 0, 10000)
    return changes


class OperationEngine:
    """Applies commands and establishes the rollback policy boundary."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def create(self, tokens):
        """CREATE id color opacity position direction."""
        if len(tokens) != 5:
            raise LexError("BAD_ARITY")
        entity = build_entity(tokens[0], tokens[1],
                              parse_int(tokens[2], 0, 10000),
                              parse_int(tokens[3], 0, 10000), tokens[4])
        self.registry.add(entity)
        self.journal.record("create", entity, None)
        return ("CREATED id=%s strength=%d alert=%s"
                % (entity.ident, strength(entity), alert_tag(entity)))

    def update(self, tokens):
        """UPDATE id key=value [key=value ...]."""
        if len(tokens) < 2:
            raise LexError("BAD_ARITY")
        current = self.registry.get(tokens[0])
        changes = parse_changes(tokens[1:])
        updated = with_changes(current, changes)
        if same_entity(current, updated):
            raise LexError("NOCHANGE")
        self.registry.replace(updated)
        self.journal.record("update", updated, current)
        return ("UPDATED id=%s strength=%d alert=%s"
                % (updated.ident, strength(updated), alert_tag(updated)))

    def remove(self, tokens):
        """REMOVE id and retain an undo snapshot."""
        if len(tokens) != 1:
            raise LexError("BAD_ARITY")
        entity = self.registry.get(tokens[0])
        self.registry.delete(entity.ident)
        self.journal.record("remove", entity, entity)
        return "REMOVED id=%s remaining=%d" % (entity.ident, len(self.registry))

    def rollback(self, tokens):
        """ROLLBACK n, undoing state-changing history only."""
        if len(tokens) != 1:
            raise LexError("BAD_ARITY")
        amount = parse_int(tokens[0], 0, 1000000)
        applied = self.journal.rollback(self.registry, amount)
        return "ROLLBACK applied=%d remaining=%d" % (applied, len(self.journal))
