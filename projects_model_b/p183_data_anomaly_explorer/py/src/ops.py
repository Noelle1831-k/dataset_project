"""Stateful mutation operations with policy validation."""

from domain import MAX_POINTS, build_dataset, clone_dataset
from journal import Journal
from lexer import LexError, decode_id, decode_int, decode_values
from registry import Registry


def check_keys(args, allowed):
    """Reject unknown fields as a syntax error."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")


def require_keys(args, required):
    """Reject missing fields before command-specific work begins."""
    for key in required:
        if key not in args:
            raise LexError("BAD_ARG")


class OperationEngine:
    """Owns the registry and coordinates every state change."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def register(self, args):
        """Create a dataset and journal the insertion."""
        try:
            check_keys(args, {"id", "name", "values", "sensitivity"})
            require_keys(args, {"id", "name", "values"})
            ident = decode_id(args["id"])
            name = decode_id(args["name"])
            values = decode_values(args["values"])
            sensitivity = decode_int(args.get("sensitivity", "50"), 1, 100)
            if self.registry.contains(ident):
                return ["ERR DUPLICATE"]
            dataset = build_dataset(ident, name, values, sensitivity)
            self.registry.put(dataset)
            self.journal.record_create(ident)
            return ["OK REGISTER id=%s n=%d" % (ident, len(values))]
        except (LexError, ValueError):
            return ["ERR BAD_ARG"]

    def update(self, args):
        """Append one observation after recording the prior state."""
        try:
            check_keys(args, {"id", "add"})
            require_keys(args, {"id", "add"})
            ident = decode_id(args["id"])
            value = decode_int(args["add"], 0, 1000000)
            dataset = self.registry.get(ident)
            if dataset is None:
                return ["ERR NOT_FOUND"]
            if len(dataset.values) >= MAX_POINTS:
                return ["ERR BAD_ARG"]
            self.journal.record_update(dataset)
            dataset.values.append(value)
            return ["OK UPDATE id=%s n=%d" % (ident, len(dataset.values))]
        except (LexError, ValueError):
            return ["ERR BAD_ARG"]

    def remove(self, args):
        """Delete an existing dataset and remember its full contents."""
        try:
            check_keys(args, {"id"})
            require_keys(args, {"id"})
            ident = decode_id(args["id"])
            dataset = self.registry.get(ident)
            if dataset is None:
                return ["ERR NOT_FOUND"]
            self.journal.record_remove(clone_dataset(dataset))
            self.registry.remove(ident)
            return ["OK REMOVE id=%s" % ident]
        except (LexError, ValueError):
            return ["ERR BAD_ARG"]

    def rollback(self, args):
        """Reverse a contiguous suffix of successful mutations atomically."""
        try:
            check_keys(args, {"steps"})
            require_keys(args, {"steps"})
            steps = decode_int(args["steps"], 1, 64)
        except (LexError, ValueError):
            return ["ERR BAD_ARG"]
        if steps > self.journal.count():
            return ["ERR EMPTY"]
        restored = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d restored=%d" % (steps, restored)]
