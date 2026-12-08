"""Stateful registration, upgrade, removal and rollback policy."""
from domain import FIELD_LIMITS, KINDS, is_valid_int, make_planet, status_of, upgrade_value
from lexer import parse_choice, parse_id, parse_int


class OperationEngine:
    """Applies validated mutations and journals successful state changes."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a colony from REGISTER arguments."""
        if len(tokens) != 6:
            return "ERR ARG"
        valid, pid = parse_id(tokens[1])
        if not valid:
            return "ERR SYNTAX"
        kind_ok, kind = parse_choice(tokens[2], KINDS)
        if not kind_ok:
            return "ERR SYNTAX"
        values = []
        for token in tokens[3:6]:
            ok, value, error = parse_int(token, 0, 100)
            if not ok:
                return "ERR " + error
            values.append(value)
        if self.registry.find(pid) is not None:
            return "ERR EXISTS"
        planet = make_planet(pid, kind, values[0], values[1], values[2])
        if not self.registry.add(planet):
            return "ERR CAPACITY"
        self.journal.record(self.registry)
        return "OK REGISTER %s %s" % (pid, status_of(planet))

    def upgrade(self, tokens):
        """Apply a bounded statistic increment and journal it."""
        if len(tokens) != 4:
            return "ERR ARG"
        valid, pid = parse_id(tokens[1])
        if not valid:
            return "ERR SYNTAX"
        field = tokens[2]
        if field not in FIELD_LIMITS:
            return "ERR SYNTAX"
        ok, amount, error = parse_int(tokens[3], 1, 20)
        if not ok:
            return "ERR " + error
        planet = self.registry.find(pid)
        if planet is None:
            return "ERR NOT_FOUND"
        proposed = upgrade_value(planet, field, amount)
        if proposed is None or not is_valid_int(proposed, field):
            return "ERR RANGE"
        setattr(planet, field, proposed)
        self.journal.record(self.registry)
        return "OK UPGRADE %s %s %d %s" % (
            pid, field, proposed, status_of(planet))

    def remove(self, tokens):
        """Delete an existing colony and record the new state."""
        if len(tokens) != 2:
            return "ERR ARG"
        valid, pid = parse_id(tokens[1])
        if not valid:
            return "ERR SYNTAX"
        if not self.registry.remove(pid):
            return "ERR NOT_FOUND"
        self.journal.record(self.registry)
        return "OK REMOVE %s" % pid

    def rollback(self, tokens):
        """Replay backward by an exact number of journal entries."""
        if len(tokens) != 2:
            return "ERR ARG"
        ok, steps, error = parse_int(tokens[1], 1, 1000)
        if not ok:
            return "ERR " + error
        restored = self.journal.rollback(steps, self.registry)
        if restored is None:
            return "ERR HISTORY"
        return "OK ROLLBACK %d %d" % (steps, restored)
