"""Stateful element operations and their mutation policies."""
from lexer import CliError, decode_word, require_fields
from domain import Grid, build_element, build_grid, update_element
from journal import parse_rollback

ADD_FIELDS = ("id", "kind", "x", "y", "w", "h", "layer", "style", "label")
CORE_FIELDS = ("id", "kind", "x", "y", "w", "h", "layer", "style")
UPDATE_FIELDS = ("id", "kind", "x", "y", "w", "h", "layer", "style", "label")


class OperationEngine:
    """Coordinates registry mutations with validated domain builders."""

    def __init__(self, registry, journal, grid=None):
        self.registry = registry
        self.journal = journal
        self.grid = grid if grid is not None else Grid()

    def add(self, fields):
        """Validate and add a new element, journaling the prior state."""
        require_fields(fields, ADD_FIELDS, CORE_FIELDS)
        entry = build_element(fields)
        if self.registry.has(entry.id):
            raise CliError("DUP")
        self.journal.record(self.registry)
        self.registry.add(entry)
        return entry.id

    def update(self, fields):
        """Validate and apply changes to one existing element."""
        require_fields(fields, UPDATE_FIELDS, ("id",))
        element_id = decode_word(fields["id"], "id")
        entry = self.registry.get(element_id)
        candidate = update_element(entry, fields)
        self.journal.record(self.registry)
        self.registry.replace(candidate)
        return element_id

    def remove(self, fields):
        """Remove one existing element after recording its prior state."""
        require_fields(fields, ("id",), ("id",))
        element_id = decode_word(fields["id"], "id")
        self.registry.get(element_id)
        self.journal.record(self.registry)
        self.registry.remove(element_id)
        return element_id

    def rollback(self, fields):
        """Replay one or more prior snapshots."""
        steps = parse_rollback(fields)
        return self.journal.rollback(self.registry, steps)

    def set_grid(self, fields):
        """Replace the template grid; this is configuration, not history."""
        require_fields(fields, ("cols", "rows", "cell", "gap"),
                       ("cols", "rows", "cell", "gap"))
        self.grid = build_grid(fields)
        return self.grid
