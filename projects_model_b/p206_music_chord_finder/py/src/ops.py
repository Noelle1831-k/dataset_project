"""Stateful chord operations and policy enforcement."""
from domain import apply_patch, build_event, render_event, validate_number
from journal import JournalLog
from lexer import parse_int
from registry import Registry


class OperationEngine:
    """Coordinates registry mutation with a pre-write journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    @staticmethod
    def _fields(event):
        return (f"id={event.id} chord={event.chord} quality={event.quality} "
                f"beats={event.beats} velocity={event.velocity}")

    def add(self, args):
        """Register a new chord event."""
        event, error = build_event(args)
        if error is not None:
            return [error]
        if self.registry.contains(event.id):
            return ["ERR EXISTS"]
        self.journal.record(self.registry.snapshot())
        self.registry.add(event)
        return [f"OK ADD {self._fields(event)}"]

    def update(self, args):
        """Patch one existing event after validating every field."""
        if "id" not in args:
            return ["ERR ARG"]
        event_id = validate_number("id", args["id"])
        if event_id is None:
            return ["ERR ARG"]
        base = self.registry.get(event_id)
        if base is None:
            return ["ERR NOT_FOUND"]
        patch = {key: value for key, value in args.items() if key != "id"}
        event, error = apply_patch(base, patch)
        if event is None:
            return [error]
        self.journal.record(self.registry.snapshot())
        self.registry.replace(event)
        return [f"OK UPDATE {self._fields(event)}"]

    def remove(self, args):
        """Remove an existing event."""
        if set(args) != {"id"}:
            return ["ERR ARG"]
        event_id = validate_number("id", args["id"])
        if event_id is None:
            return ["ERR ARG"]
        if not self.registry.contains(event_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        self.registry.remove(event_id)
        return [f"OK REMOVE id={event_id} count={self.registry.count()}"]

    def inspect(self, args):
        """Render one event without changing state."""
        if set(args) != {"id"}:
            return ["ERR ARG"]
        event_id = validate_number("id", args["id"])
        if event_id is None:
            return ["ERR ARG"]
        event = self.registry.get(event_id)
        if event is None:
            return ["ERR NOT_FOUND"]
        return [render_event(event)]

    def rollback(self, args):
        """Undo the most recent successful mutations."""
        if set(args) != {"steps"}:
            return ["ERR ARG"]
        steps = parse_int(args["steps"], 1, 64)
        if steps is None:
            return ["ERR ARG"]
        return self.journal.rollback(self.registry, steps)
