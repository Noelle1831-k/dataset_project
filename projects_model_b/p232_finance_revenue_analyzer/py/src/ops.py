"""Stateful command operations and revenue policy enforcement."""
from domain import build_source, MAX_MONEY
from lexer import LexError, check_args, decode_int
from journal import JournalLog
import metrics
import search


class OperationEngine:
    """Applies validated commands against one registry and journal."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def execute(self, command, args):
        handlers = {
            "REGISTER": self.register,
            "BOOK": self.book,
            "ADJUST": self.adjust,
            "REMOVE": self.remove,
            "FILTER": self.filter_sources,
            "REPORT": self.report,
            "ROLLBACK": self.rollback,
        }
        if command not in handlers:
            raise LexError("SYNTAX")
        return handlers[command](args)

    def register(self, args):
        check_args(args, ("id", "name", "category", "target"),
                   ("id", "name", "category", "target"))
        target = decode_int(args["target"], 0, MAX_MONEY)
        try:
            source = build_source(args["id"], args["name"],
                                  args["category"], target)
        except ValueError:
            raise LexError("ARG")
        if self.registry.get(source.source_id) is not None:
            raise LexError("DUPLICATE")
        self.journal.remember(self.registry, "REGISTER")
        self.registry.add(source)
        return [f"OK REGISTER {source.source_id}"]

    def book(self, args):
        check_args(args, ("id", "amount"), ("id", "amount"))
        amount = decode_int(args["amount"], 1, MAX_MONEY)
        source = self.must_get(args["id"])
        self.journal.remember(self.registry, "BOOK")
        source.revenue += amount
        return [f"OK BOOK {source.source_id} {source.revenue}"]

    def adjust(self, args):
        check_args(args, ("id", "delta"), ("id", "delta"))
        delta = decode_int(args["delta"], -MAX_MONEY, MAX_MONEY)
        source = self.must_get(args["id"])
        new_revenue = source.revenue + delta
        if new_revenue < 0:
            raise LexError("STATE")
        self.journal.remember(self.registry, "ADJUST")
        source.revenue = new_revenue
        return [f"OK ADJUST {source.source_id} {source.revenue}"]

    def remove(self, args):
        check_args(args, ("id",), ("id",))
        source = self.must_get(args["id"])
        self.journal.remember(self.registry, "REMOVE")
        self.registry.remove(source.source_id)
        return [f"OK REMOVE {source.source_id}"]

    def must_get(self, source_id):
        source = self.registry.get(source_id)
        if source is None:
            raise LexError("NOT_FOUND")
        return source

    def filter_sources(self, args):
        check_args(args, ("category", "min", "max"))
        category = args.get("category")
        low = decode_int(args["min"], 0, MAX_MONEY * 1000) if "min" in args else 0
        high = decode_int(args["max"], 0, MAX_MONEY * 1000) if "max" in args else MAX_MONEY * 1000
        if category is not None and category not in ("product", "service", "subscription", "other"):
            raise LexError("ARG")
        if low > high:
            raise LexError("RANGE")
        rows = search.filter_sources(self.registry.values(), category, low, high)
        return metrics.render_filter(rows)

    def report(self, args):
        check_args(args, ())
        return metrics.render_report(self.registry.values())

    def rollback(self, args):
        check_args(args, ())
        count = self.journal.rollback(self.registry)
        if count is None:
            raise LexError("EMPTY")
        return [f"OK ROLLBACK {count}"]
