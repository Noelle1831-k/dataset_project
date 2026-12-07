"""Stateful catalog mutations with policy checks and rollback capture."""
from domain import build_product, numeric_fields, product_id
from lexer import LexError
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Coordinates repository changes and their undo journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, args):
        """Create a product after validating every field and uniqueness."""
        product = build_product(args)
        if self.registry.get(product.pid) is not None:
            raise LexError("EXISTS", "duplicate product")
        self.journal.capture(self.registry.snapshot())
        self.registry.add(product)
        return product.pid

    def update(self, args):
        """Replace price, stock and rating for one existing product."""
        if not args:
            raise LexError("SYNTAX", "UPDATE expects an id")
        pid = product_id(args[0])
        current = self.registry.get(pid)
        if current is None:
            raise LexError("NOT_FOUND", "unknown product")
        price, stock, rating = numeric_fields(args[1:])
        self.journal.capture(self.registry.snapshot())
        self.registry.put(
            type(current)(pid, current.name, current.category, price, stock, rating)
        )
        return pid

    def remove(self, args):
        """Delete a product, recording the pre-delete snapshot."""
        if len(args) != 1:
            raise LexError("SYNTAX", "REMOVE expects one id")
        pid = product_id(args[0])
        if self.registry.get(pid) is None:
            raise LexError("NOT_FOUND", "unknown product")
        self.journal.capture(self.registry.snapshot())
        self.registry.remove(pid)
        return pid

    def rollback(self, args):
        """Undo one or more mutations with an explicit positive depth."""
        steps = 1
        if len(args) > 1:
            raise LexError("SYNTAX", "ROLLBACK expects zero or one value")
        if args:
            if not args[0].isdigit() or int(args[0]) < 1 or int(args[0]) > 100:
                raise LexError("ARG", "rollback steps out of bounds")
            steps = int(args[0])
        return self.journal.undo(self.registry, steps)
