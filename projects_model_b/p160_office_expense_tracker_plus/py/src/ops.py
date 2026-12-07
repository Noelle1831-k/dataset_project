"""Stateful expense operations and mutation policy."""

from domain import build_expense, is_over_budget
from lexer import CommandError


class OperationEngine:
    """Apply validated CRUD operations while preserving rollback history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, action):
        self.journal.record(self.registry)
        action()
        self.registry.revision += 1
        return self.registry.revision

    def register(self, expense_id, category, amount_cents):
        """Create a unique active expense."""
        if self.registry.contains(expense_id):
            raise CommandError("DUPLICATE")
        record = build_expense(expense_id, category, amount_cents, self.registry.revision + 1)
        self._commit(lambda: self.registry.add(record))
        return f"OK REGISTER id={expense_id} category={category} amount_cents={amount_cents} count={self.registry.active_count()}"

    def update(self, expense_id, amount_cents, category=None):
        """Atomically replace amount and, optionally, category."""
        old = self.registry.require(expense_id)
        next_category = old.category if category is None else category
        next_record = build_expense(expense_id, next_category, amount_cents, self.registry.revision + 1)

        def apply():
            self.registry.add(next_record)

        self._commit(apply)
        return f"OK UPDATE id={expense_id} amount_cents={amount_cents} category={next_category} count={self.registry.active_count()}"

    def remove(self, expense_id):
        """Remove an existing expense and expose the reduced count."""
        self.registry.require(expense_id)
        self._commit(lambda: self.registry.remove(expense_id))
        return f"OK REMOVE id={expense_id} count={self.registry.active_count()}"

    def budget(self, category, limit_cents):
        """Set or replace a category budget."""
        self._commit(lambda: self.registry.set_budget(category, limit_cents))
        spend = self.registry.spend_for(category)
        over = 1 if is_over_budget(spend, limit_cents) else 0
        return f"OK BUDGET category={category} limit_cents={limit_cents} spend_cents={spend} over_budget={over}"

    def rollback(self, steps):
        """Undo successful mutations and report the restored revision."""
        actual = self.journal.rollback(self.registry, steps)
        return f"ROLLBACK restored={actual} rev={self.registry.revision} count={self.registry.active_count()}"
