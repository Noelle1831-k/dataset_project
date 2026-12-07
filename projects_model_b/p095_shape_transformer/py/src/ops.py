"""Stateful registration, transform, removal, and rollback operations."""

from domain import build_shape
from lexer import parse_int, require_keys


class OperationEngine:
    """Coordinates domain mutations with journal snapshots."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Validate and insert a shape, rejecting duplicate identities."""
        shape, error = build_shape(args)
        if error is not None:
            return ["ERR " + error]
        if self.registry.get(shape.ident) is not None:
            return ["ERR EXISTS"]
        if not self.registry.add(shape):
            return ["ERR FULL"]
        version = self.journal.commit(self.registry)
        return ["OK REGISTER id=%s version=%d area=%d" %
                (shape.ident, version, shape.area())]

    def transform(self, args):
        """Apply one named transform atomically after full validation."""
        if "id" not in args or "op" not in args:
            return ["ERR ARG"]
        ident, op = args["id"], args["op"]
        allowed = {"id", "op"}
        if op == "move":
            allowed.update(("dx", "dy"))
        elif op == "scale":
            allowed.add("factor")
        elif op == "rotate":
            allowed.add("angle")
        elif op == "skew":
            allowed.add("sx")
        elif op == "distort":
            allowed.add("amount")
        else:
            return ["ERR ARG"]
        bad_key = require_keys(args, allowed, set())
        if bad_key is not None:
            return ["ERR " + bad_key]
        shape = self.registry.get(ident)
        if shape is None:
            return ["ERR NOT_FOUND"]
        if op == "move":
            if "dx" not in args and "dy" not in args:
                return ["ERR ARG"]
            dx = parse_int(args.get("dx", "0"), -10000, 10000)
            dy = parse_int(args.get("dy", "0"), -10000, 10000)
            if dx is None or dy is None:
                return ["ERR ARG"]
            shape.x += dx
            shape.y += dy
        elif op == "scale":
            factor = parse_int(args.get("factor"), 10, 400)
            if factor is None:
                return ["ERR ARG"]
            shape.scale = factor
        elif op == "rotate":
            angle = parse_int(args.get("angle"), -3600, 3600)
            if angle is None:
                return ["ERR ARG"]
            shape.rot = (shape.rot + angle) % 360
        elif op == "skew":
            skew = parse_int(args.get("sx"), -80, 80)
            if skew is None:
                return ["ERR ARG"]
            shape.skew = skew
        else:
            amount = parse_int(args.get("amount"), 0, 50)
            if amount is None:
                return ["ERR ARG"]
            shape.distort = amount
        shape.transforms += 1
        version = self.journal.commit(self.registry)
        return ["OK TRANSFORM id=%s op=%s version=%d area=%d" %
                (shape.ident, op, version, shape.area())]

    def remove(self, args):
        """Delete one shape and journal the resulting state."""
        bad_key = require_keys(args, {"id"}, {"id"})
        if bad_key is not None:
            return ["ERR " + bad_key]
        shape = self.registry.remove(args["id"])
        if shape is None:
            return ["ERR NOT_FOUND"]
        version = self.journal.commit(self.registry)
        return ["OK REMOVE id=%s version=%d" % (shape.ident, version)]

    def rollback(self, args):
        """Restore a prior snapshot; later versions become unreachable."""
        bad_key = require_keys(args, {"version"}, {"version"})
        if bad_key is not None:
            return ["ERR " + bad_key]
        target = parse_int(args["version"], 0, self.journal.version)
        if target is None or not self.journal.restore(self.registry, target):
            return ["ERR VERSION"]
        return ["OK ROLLBACK version=%d shapes=%d" %
                (self.journal.version, self.registry.count())]
