"""Stateful expense operations and budget-threshold policy rules."""

from domain import Expense, Snapshot, classify_spend
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Applies validated commands while keeping registry and history aligned."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, ident, category, amount, day):
        """Create a unique expense or return a domain error."""
        if self.registry.find(ident) is not None:
            return None, "ERR DUPLICATE"
        expense = Expense(ident, category, amount, day)
        self.registry.add(expense)
        self.journal.record(Snapshot("REGISTER", ident=ident))
        return [f"OK REGISTER {ident}"], None

    def update(self, ident, amount, day):
        """Patch amount/day and remember the previous pair."""
        expense = self.registry.find(ident)
        if expense is None:
            return None, "ERR NOT_FOUND"
        self.journal.record(Snapshot("UPDATE", ident, amount=expense.amount, day=expense.day))
        self.registry.update(ident, amount, day)
        return [f"OK UPDATE {ident}"], None

    def remove(self, ident):
        """Delete an expense while snapshotting its complete record."""
        expense = self.registry.find(ident)
        if expense is None:
            return None, "ERR NOT_FOUND"
        snap = Snapshot("REMOVE", ident, expense.category, expense.amount, expense.day)
        self.journal.record(snap)
        self.registry.remove(ident)
        return [f"OK REMOVE {ident}"], None

    def set_budget(self, category, limit_cents):
        """Upsert a category ceiling with a restore-or-drop snapshot."""
        old = self.registry.budget(category)
        snap = Snapshot("BUDGET", category=category, had_budget=old is not None,
                        limit_cents=old if old is not None else 0)
        self.journal.record(snap)
        self.registry.set_budget(category, limit_cents)
        return [f"OK BUDGET {category} {limit_cents}"], None

    def rollback(self, steps):
        """Undo a requested number of mutations if history is sufficient."""
        if steps > self.journal.size():
            return None, "ERR NO_HISTORY"
        applied = self.journal.rollback(steps, self.registry)
        return [f"OK ROLLBACK {applied} {self.journal.size()}"], None


def budget_alert(registry, category):
    """Return the category's policy status and any positive overspend amount."""
    spent = registry.category_total(category)
    limit = registry.budget(category)
    status, used = classify_spend(spent, limit)
    over = max(0, spent - limit) if limit is not None else 0
    return {"category": category, "spent": spent, "limit": limit,
            "status": status, "used_bps": used, "over": over}
