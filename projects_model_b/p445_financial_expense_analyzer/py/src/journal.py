"""Mutation history, inverse snapshots and deterministic rollback replay."""

from domain import Snapshot


class JournalLog:
    """Append-only log of inverse snapshots for all successful mutations."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot):
        """Append one inverse snapshot just before a mutation."""
        self.entries.append(snapshot)

    def size(self):
        """Return the number of undoable mutations."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Undo the newest snapshots first and return the applied count."""
        applied = 0
        while applied < steps and self.entries:
            snap = self.entries.pop()
            self._apply(snap, registry)
            applied += 1
        return applied

    def _apply(self, snap, registry):
        """Replay exactly one inverse snapshot against a registry."""
        if snap.action == "REGISTER":
            registry.remove(snap.ident)
            return
        if snap.action == "UPDATE":
            registry.update(snap.ident, snap.amount, snap.day)
            return
        if snap.action == "REMOVE":
            from domain import Expense
            registry.restore(Expense(snap.ident, snap.category, snap.amount, snap.day))
            return
        if snap.action == "BUDGET":
            if snap.had_budget:
                registry.set_budget(snap.category, snap.limit_cents)
            else:
                registry.drop_budget(snap.category)
