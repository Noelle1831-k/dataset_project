"""Mutation policy engine for registration, edits, removal and rollback."""
from domain import apply_update, make_receipt
from lexer import InputError, check_fields, parse_int, validate_id


class OperationEngine:
    """Applies stateful receipt operations and emits protocol lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create one validated receipt."""
        receipt = make_receipt(fields)
        if self.registry.has(receipt.id):
            raise InputError("EXISTS")
        self.journal.record(self.registry)
        self.registry.add(receipt)
        return "OK REGISTER {}".format(receipt.id)

    def update(self, fields):
        """Apply a partial edit to an existing receipt."""
        if "id" not in fields:
            raise InputError("BAD_ARG")
        identifier = validate_id(fields["id"])
        base = self.registry.get(identifier)
        if base is None:
            raise InputError("NOT_FOUND")
        updated = apply_update(base, fields)
        self.journal.record(self.registry)
        self.registry.replace(updated)
        return "OK UPDATE {}".format(identifier)

    def remove(self, fields):
        """Delete one active receipt."""
        check_fields(fields, ("id",), ("id",))
        identifier = validate_id(fields["id"])
        if not self.registry.has(identifier):
            raise InputError("NOT_FOUND")
        self.journal.record(self.registry)
        self.registry.remove(identifier)
        return "OK REMOVE {}".format(identifier)

    def inspect(self, fields):
        """Return the receipt addressed by the sole id field."""
        check_fields(fields, ("id",), ("id",))
        identifier = validate_id(fields["id"])
        receipt = self.registry.get(identifier)
        if receipt is None:
            raise InputError("NOT_FOUND")
        return receipt

    def rollback(self, fields):
        """Undo the requested number of successful mutations."""
        check_fields(fields, ("steps",), ("steps",))
        steps = parse_int(fields["steps"], 0, 10000)
        if not self.journal.rollback(self.registry, steps):
            raise InputError("EMPTY")
        return "OK ROLLBACK {}".format(steps)
