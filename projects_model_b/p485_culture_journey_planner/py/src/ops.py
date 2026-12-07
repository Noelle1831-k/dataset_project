"""Stateful mutations, policy validation and rollback commands."""
from domain import CATEGORIES, build_site
from lexer import decode_arg, valid_token

class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if len(args) != 6:
            return False, ["ERR BAD_ARG"]
        sid, country, city, category = args[0], args[1], args[2], args[3]
        rating = decode_arg(args[4], "int", 0, 100)
        cost = decode_arg(args[5], "int", 0, 1000000)
        if not all(valid_token(x) for x in (sid, country, city)) or rating is None or cost is None:
            return False, ["ERR BAD_ARG"]
        site = build_site(sid, country, city, category, rating, cost)
        if site is None:
            return False, ["ERR BAD_CATEGORY"]
        if not self.registry.add(site):
            return False, ["ERR DUP_ID"]
        self.journal.record(self.registry)
        return True, [f"OK REGISTER {sid}"]

    def update(self, args):
        if len(args) != 3:
            return False, ["ERR BAD_ARG"]
        sid, field, value = args
        site = self.registry.get(sid)
        if site is None:
            return False, ["ERR NOT_FOUND"]
        if field not in ("country", "city", "category", "rating", "cost"):
            return False, ["ERR BAD_FIELD"]
        if field in ("rating", "cost"):
            high = 100 if field == "rating" else 1000000
            parsed = decode_arg(value, "int", 0, high)
        elif field == "category":
            parsed = value if value in CATEGORIES else None
        else:
            parsed = value if valid_token(value) else None
        if parsed is None:
            return False, ["ERR BAD_ARG"]
        setattr(site, field, parsed)
        self.journal.record(self.registry)
        return True, [f"OK UPDATE {sid} {field}"]

    def remove(self, args):
        if len(args) != 1:
            return False, ["ERR BAD_ARG"]
        if not self.registry.remove(args[0]):
            return False, ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        return True, [f"OK REMOVE {args[0]}"]

    def rollback(self, args):
        if len(args) > 1:
            return False, ["ERR BAD_ARG"]
        steps = decode_arg(args[0], "int", 0, 10000) if args else 1
        if steps is None:
            return False, ["ERR BAD_ARG"]
        size = self.journal.rollback(self.registry, steps)
        if size is None:
            return False, ["ERR RANGE"]
        return True, [f"OK ROLLBACK {steps} {size}"]
