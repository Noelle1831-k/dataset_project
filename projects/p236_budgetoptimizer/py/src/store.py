"""In-memory entity containers and the undo ledger representation."""


class Entry(object):
    """One income or expense row."""

    def __init__(self, ident, kind, cat, cents):
        self.id = ident
        self.kind = kind
        self.cat = cat
        self.cents = cents

    def sortkey(self):
        """Newest-style listing order: amount desc, category, then id."""
        return (-self.cents, self.cat, self.id)

    def signed(self):
        return -self.cents if self.kind == "OUT" else self.cents


class LedgerAction(object):
    """Inverse operation captured for the bounded undo stack."""

    def __init__(self, op, payload):
        self.op = op
        self.payload = payload


class Store(object):
    """All mutable budgeting state for one engine instance."""

    def __init__(self):
        self.entries = {}
        self.goals = {}
        self.ledger = []

    def add(self, entry):
        self.entries[entry.id] = entry

    def get(self, ident):
        return self.entries.get(ident)

    def remove(self, ident):
        return self.entries.pop(ident, None)

    def expenses(self):
        pool = []
        for entry in self.entries.values():
            if entry.kind == "OUT":
                pool.append(entry)
        return pool

    def incomes(self):
        pool = []
        for entry in self.entries.values():
            if entry.kind == "IN":
                pool.append(entry)
        return pool

    def push(self, op, payload):
        self.ledger.append(LedgerAction(op, payload))

    def pop(self):
        if not self.ledger:
            return None
        return self.ledger.pop()

    def expense_total(self):
        total = 0
        for entry in self.expenses():
            total += entry.cents
        return total

    def income_total(self):
        total = 0
        for entry in self.incomes():
            total += entry.cents
        return total
