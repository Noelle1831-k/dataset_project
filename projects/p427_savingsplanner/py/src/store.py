"""Core account container and state initialization."""

MAX_ACCOUNTS = 256
MONEY_LIMIT = 100000000000


def make_account(acc_id, name, target):
    """Build a fresh account record with a zero balance."""
    return {"id": acc_id, "name": name, "balance": 0, "target": target}


class Store:
    """Holds accounts keyed by id plus the undo journal."""

    def __init__(self):
        self.accounts = {}
        self.history = []
        self.op_count = 0

    def count(self):
        return len(self.accounts)

    def has(self, acc_id):
        return acc_id in self.accounts

    def get(self, acc_id):
        return self.accounts.get(acc_id)

    def add(self, account):
        self.accounts[account["id"]] = account

    def remove(self, acc_id):
        if acc_id in self.accounts:
            del self.accounts[acc_id]

    def is_full(self):
        return len(self.accounts) >= MAX_ACCOUNTS

    def snapshot(self):
        """Ordered account references sorted by identifier."""
        return [self.accounts[key] for key in sorted(self.accounts.keys())]

    def totals(self):
        total_balance = 0
        total_target = 0
        for acc in self.accounts.values():
            total_balance += acc["balance"]
            total_target += acc["target"]
        return (total_balance, total_target)

    def balances(self):
        """Balances in ascending order, used by the statistics report."""
        values = []
        for acc in self.accounts.values():
            values.append(acc["balance"])
        values.sort()
        return values
