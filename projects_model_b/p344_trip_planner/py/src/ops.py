"""Stateful mutation policies and rollback orchestration."""
from domain import apply_update, build_route, build_update
from journal import JournalLog
from lexer import parse_int
from registry import Registry


class OperationEngine:
    """Applies route create/update/remove transitions atomically."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, tokens):
        route = build_route(tokens)
        if route is None:
            return "ERR SYNTAX"
        if self.registry.contains(route.route_id):
            return "ERR EXISTS"
        self.registry.put(route)
        self.journal.record(None, route)
        return f"OK REGISTER {route.route_id}"

    def update(self, tokens):
        decoded = build_update(tokens)
        if decoded is None:
            return "ERR BAD_ARG"
        route_id, fields = decoded
        old = self.registry.get(route_id)
        if old is None:
            return "ERR NOT_FOUND"
        fresh = apply_update(old, fields)
        self.registry.put(fresh)
        self.journal.record(old, fresh)
        return f"OK UPDATE {route_id}"

    def remove(self, tokens):
        if len(tokens) != 1:
            return "ERR SYNTAX"
        if not self.registry.contains(tokens[0]):
            return "ERR NOT_FOUND"
        old = self.registry.remove(tokens[0])
        self.journal.record(old, old)
        return f"OK REMOVE {tokens[0]}"

    def rollback(self, tokens):
        if len(tokens) != 1:
            return "ERR SYNTAX"
        steps = parse_int(tokens[0], 1, 100)
        if steps is None:
            return "ERR BAD_ARG"
        if steps > self.journal.size():
            return "ERR EMPTY"
        actual = self.journal.rollback(self.registry, steps)
        return f"OK ROLLBACK {actual}"
