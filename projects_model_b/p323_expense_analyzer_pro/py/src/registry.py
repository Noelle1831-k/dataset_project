"""Indexed expense repository with aggregate counters."""
from domain import MAX_CATS, MAX_RECORDS, Expense


class Registry:
    """Primary record store keyed by id plus per-category budgets."""

    def __init__(self):
        self.records = {}
        self.order = []
        self.budgets = {}
        self.total_cents = 0

    def count(self):
        """Number of live expense records."""
        return len(self.records)

    def has(self, rid):
        """Membership test for one record id."""
        return rid in self.records

    def get(self, rid):
        """Lookup helper returning None when absent."""
        return self.records.get(rid)

    def category_count(self):
        """Number of distinct categories carrying a budget."""
        return len(self.budgets)

    def insert(self, rec):
        """Append a record, rejecting duplicates and overflow."""
        if rec.rid in self.records or len(self.records) >= MAX_RECORDS:
            return False
        self.records[rec.rid] = rec
        self.order.append(rec.rid)
        self.total_cents += rec.cents
        return True

    def replace(self, rid, rec):
        """Overwrite an existing record and adjust the total."""
        old = self.records.get(rid)
        if old is None:
            return False
        self.total_cents += rec.cents - old.cents
        self.records[rid] = rec
        return True

    def remove(self, rid):
        """Delete a record and shrink the running total."""
        old = self.records.pop(rid, None)
        if old is None:
            return False
        self.order.remove(rid)
        self.total_cents -= old.cents
        return True

    def set_budget(self, category, cents):
        """Store a category budget, guarding the category ceiling."""
        if category not in self.budgets and len(self.budgets) >= MAX_CATS:
            return False
        self.budgets[category] = cents
        return True

    def budget_of(self, category):
        """Budget lookup with a zero default."""
        return self.budgets.get(category, 0)

    def categories(self):
        """Sorted union of budgeted and spending categories."""
        names = set(self.budgets)
        for rec in self.records.values():
            names.add(rec.category)
        return sorted(names)

    def spend_by_category(self):
        """Aggregate spend totals per category."""
        totals = {}
        for rec in self.records.values():
            totals[rec.category] = totals.get(rec.category, 0) + rec.cents
        return totals

    def live_records(self):
        """Records in stable insertion order."""
        return [self.records[rid] for rid in self.order if rid in self.records]

    def snapshot(self):
        """Detached deep copy used by the journal."""
        return {"records": {k: v.clone() for k, v in self.records.items()},
                "order": list(self.order), "budgets": dict(self.budgets)}

    def restore(self, snap):
        """Reinstate a snapshot and recompute aggregate counters."""
        self.records = {k: v.clone() for k, v in snap["records"].items()}
        self.order = list(snap["order"])
        self.budgets = dict(snap["budgets"])
        self.recalc()

    def recalc(self):
        """Recompute the running total from live records."""
        total = 0
        for rec in self.records.values():
            total += rec.cents
        self.total_cents = total

    def empty_expense(self):
        """Typed sentinel used by callers probing for absence."""
        return Expense(0, "", 0, 1)
