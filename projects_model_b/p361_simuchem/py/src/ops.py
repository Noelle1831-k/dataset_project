"""Mutation policy, validation flow and threshold-aware operations."""

from lexer import LexError, parse_id, parse_int, require_keys
from domain import FIELD_LIMITS, MAX_CYCLES, build_reaction, simulate


class OperationEngine:
    """Coordinates registry changes with precondition checks."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _lookup(self, ident):
        item = self.registry.get(ident)
        if item is None:
            raise LexError("NOT_FOUND")
        return item

    def define(self, fields):
        """Create a uniquely identified experiment."""
        require_keys(fields, {"id", "atoms", "temp", "pressure", "catalyst"})
        ident = parse_id(fields)
        atoms = parse_int(fields, "atoms", *FIELD_LIMITS["atoms"])
        temp = parse_int(fields, "temp", *FIELD_LIMITS["temp"])
        pressure = parse_int(fields, "pressure", *FIELD_LIMITS["pressure"])
        catalyst = parse_int(fields, "catalyst", *FIELD_LIMITS["catalyst"])
        if self.registry.contains(ident):
            raise LexError("DUPLICATE")
        item = build_reaction(ident, atoms, temp, pressure, catalyst)
        self.journal.record(self.registry)
        self.registry.add(item)
        return ["OK DEFINED id=%s atoms=%d temp=%d pressure=%d catalyst=%d score=%d"
                % (ident, atoms, temp, pressure, catalyst, item.score)]

    def run(self, fields):
        """Simulate a reaction and accumulate cycles."""
        require_keys(fields, {"id", "cycles"})
        ident = parse_id(fields)
        cycles = parse_int(fields, "cycles", 1, MAX_CYCLES, default=1)
        item = self._lookup(ident)
        self.journal.record(self.registry)
        run_yield, energy, score = simulate(item, cycles)
        return ["OK RUN id=%s cycles=%d yield=%d energy=%d score=%d runs=%d"
                % (ident, cycles, run_yield, energy, score, item.runs)]

    def update(self, fields):
        """Alter one bounded condition and reset simulation state."""
        require_keys(fields, {"id", "field", "value"})
        ident = parse_id(fields)
        name = fields.get("field")
        if name is None:
            raise LexError("ARG")
        if name not in FIELD_LIMITS:
            raise LexError("ARG")
        low, high = FIELD_LIMITS[name]
        value = parse_int(fields, "value", low, high)
        item = self._lookup(ident)
        self.journal.record(self.registry)
        if name == "atoms":
            item.atoms = value
        elif name == "temp":
            item.temp = value
        elif name == "pressure":
            item.pressure = value
        else:
            item.catalyst = value
        item.rebalance()
        return ["OK UPDATED id=%s field=%s value=%d score=%d"
                % (ident, name, value, item.score)]

    def remove(self, fields):
        """Delete an active experiment."""
        require_keys(fields, {"id"})
        ident = parse_id(fields)
        self._lookup(ident)
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return ["OK REMOVED id=%s" % ident]

    def rollback(self, fields):
        """Restore the pre-mutation snapshot N steps back."""
        require_keys(fields, {"steps"})
        steps = parse_int(fields, "steps", 1, 100)
        if not self.journal.can_rollback(steps):
            raise LexError("STATE")
        state, popped = self.journal.rollback(steps)
        self.registry.restore(state)
        return ["OK ROLLBACK steps=%d rev=%d" % (popped, self.journal.revision)]
