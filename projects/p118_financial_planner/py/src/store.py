"""In-memory transaction and budget containers."""

MAX_TXNS = 512
MAX_BUDGETS = 64


class Store:
    def __init__(self):
        self.txns = []
        self.budgets = []

    def find_txn(self, txn_id):
        for txn in self.txns:
            if txn["id"] == txn_id:
                return txn
        return None

    def find_budget(self, category):
        for budget in self.budgets:
            if budget["cat"] == category:
                return budget
        return None

    def add_txn(self, txn_id, kind, category, amount, day):
        self.txns.append({
            "id": txn_id,
            "kind": kind,
            "cat": category,
            "amount": amount,
            "day": day,
        })

    def add_budget(self, category, limit):
        self.budgets.append({"cat": category, "limit": limit})

    def budget_cap(self):
        return len(self.budgets) >= MAX_BUDGETS

    def txn_cap(self):
        return len(self.txns) >= MAX_TXNS
