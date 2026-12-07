"""Mutation engine with policy checks and journal side effects."""

import domain


class OperationEngine:
    """Coordinates validation, repository writes, and undo recording."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def set_budget(self, period, limit):
        """Install or replace a budget while preserving the prior value."""
        has_old = period in self.registry.budgets
        old_limit = self.registry.budget_for(period)
        self.journal.record_budget(period, has_old, old_limit)
        self.registry.set_budget(period, limit)
        return "OK BUDGET {} {}".format(period, limit)

    def add(self, expense):
        """Insert a unique expense after the domain invariant gate."""
        if not domain.invariants_hold(expense):
            return "ERR RANGE invariant"
        if self.registry.get(expense.ident) is not None:
            return "ERR DUPLICATE {}".format(expense.ident)
        self.journal.record_add(expense)
        self.registry.put(expense)
        return "OK ADD {}".format(expense.ident)

    def update(self, ident, amount, day, category, essential):
        """Replace mutable fields, retaining the original period and id."""
        old = self.registry.get(ident)
        if old is None:
            return "ERR NOTFOUND {}".format(ident)
        candidate = domain.make_expense(ident, old.period, category, amount, day, essential)
        if not domain.invariants_hold(candidate):
            return "ERR RANGE invariant"
        self.journal.record_update(old)
        self.registry.put(candidate)
        return "OK UPDATE {}".format(ident)

    def remove(self, ident):
        """Delete an existing expense and record enough state for undo."""
        old = self.registry.get(ident)
        if old is None:
            return "ERR NOTFOUND {}".format(ident)
        self.journal.record_remove(old)
        self.registry.drop(ident)
        return "OK REMOVE {}".format(ident)
