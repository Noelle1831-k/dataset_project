"""Stateful budget operations, invariants and transaction wiring."""
from domain import build_budget, classify, clone_budget, format_row
from journal import JournalError, JournalLog
from lexer import LexError, parse_args, parse_category, parse_id, parse_uint, require
from registry import Repository

MAX_LIMIT = 1000000000
MAX_AMOUNT = 1000000000


class OperationEngine:
    """Mutation layer shared by the line-protocol router."""

    def __init__(self, repo=None, journal=None):
        self.repo = repo if repo is not None else Repository()
        self.journal = journal if journal is not None else JournalLog()

    @staticmethod
    def failed(code):
        """Build the canonical failure reply."""
        return False, [f"ERR {code}"]

    def create(self, tokens):
        """Create an active budget and journal its inverse deletion."""
        args = require(parse_args(tokens, {"id", "cat", "limit"}), ["id", "cat", "limit"])
        ident = parse_id(args["id"])
        category = parse_category(args["cat"])
        limit = parse_uint(args["limit"], MAX_LIMIT)
        if limit <= 0:
            return self.failed("ARG")
        if not self.repo.add(build_budget(ident, category, limit)):
            return self.failed("EXISTS")
        self.journal.record("CREATE", ident)
        budget = self.repo.get(ident)
        bp, state = classify(budget)
        return True, [f"OK CREATE id={ident} limit={limit} usage_bp={bp} status={state}"]

    def spend(self, tokens):
        """Add expense cents and record a compensating reduction."""
        args = require(parse_args(tokens, {"id", "amount"}), ["id", "amount"])
        ident = parse_id(args["id"])
        amount = parse_uint(args["amount"], MAX_AMOUNT)
        if amount <= 0:
            return self.failed("ARG")
        budget = self.repo.get(ident)
        if budget is None or not budget.active:
            return self.failed("NOT_FOUND")
        budget.spent += amount
        self.journal.record("SPEND", ident, amount)
        bp, state = classify(budget)
        return True, [f"OK SPEND id={ident} spent={budget.spent} usage_bp={bp} status={state}"]

    def update(self, tokens):
        """Replace a budget limit while journaling the previous value."""
        args = require(parse_args(tokens, {"id", "limit"}), ["id", "limit"])
        ident = parse_id(args["id"])
        limit = parse_uint(args["limit"], MAX_LIMIT)
        if limit <= 0:
            return self.failed("ARG")
        budget = self.repo.get(ident)
        if budget is None or not budget.active:
            return self.failed("NOT_FOUND")
        old_limit = budget.limit
        budget.limit = limit
        self.journal.record("UPDATE", ident, old_limit)
        bp, state = classify(budget)
        return True, [
            f"OK UPDATE id={ident} limit={limit} spent={budget.spent} "
            f"usage_bp={bp} status={state}"
        ]

    def remove(self, tokens):
        """Soft-delete an entity and journal its restorable snapshot."""
        args = require(parse_args(tokens, {"id"}), ["id"])
        ident = parse_id(args["id"])
        budget = self.repo.get(ident)
        if budget is None or not budget.active:
            return self.failed("NOT_FOUND")
        snapshot = clone_budget(budget)
        self.repo.mark_removed(ident)
        self.journal.record("REMOVE", ident, 0, snapshot)
        return True, [f"OK REMOVE id={ident} removed={self.repo.removed_count()}"]

    def rollback(self, tokens):
        """Replay up to the requested number of inverse transactions."""
        args = parse_args(tokens, {"n"})
        count = parse_uint(args.get("n", "1"), 1000)
        try:
            undone = self.journal.rollback(self.repo, count)
        except JournalError as exc:
            return self.failed(exc.code)
        return True, [f"OK ROLLBACK undone={undone} journal={self.journal.remaining()}"]
