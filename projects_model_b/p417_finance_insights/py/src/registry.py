"""Indexed account and transaction repository."""
from domain import INCOME, EXPENSE


class Registry:
    """Owns entities and maintains aggregate income/expense counters."""

    def __init__(self):
        self.accounts = {}
        self.transactions = {}
        self.created_accounts = 0
        self.created_txns = 0

    def account(self, account_id):
        return self.accounts.get(account_id)

    def transaction(self, txn_id):
        return self.transactions.get(txn_id)

    def add_account(self, account):
        if account.account_id in self.accounts:
            return False
        self.accounts[account.account_id] = account
        self.created_accounts += 1
        return True

    def drop_account(self, account_id):
        return self.accounts.pop(account_id, None) is not None

    def add_transaction(self, txn):
        account = self.accounts.get(txn.account_id)
        if account is None or txn.txn_id in self.transactions:
            return False
        self.transactions[txn.txn_id] = txn
        self.created_txns += 1
        self._totals(account, txn.kind, txn.amount, 1)
        return True

    def remove_transaction(self, txn_id):
        txn = self.transactions.pop(txn_id, None)
        if txn is None:
            return None
        self._totals(self.accounts[txn.account_id], txn.kind, txn.amount, -1)
        return txn

    def revise_transaction(self, txn_id, amount, category):
        txn = self.transactions.get(txn_id)
        if txn is None:
            return None
        account = self.accounts[txn.account_id]
        self._totals(account, txn.kind, txn.amount, -1)
        txn.amount = amount
        txn.category = category
        self._totals(account, txn.kind, amount, 1)
        return txn

    def _totals(self, account, kind, amount, sign):
        if kind == INCOME:
            account.income += sign * amount
        else:
            account.expense += sign * amount

    def txns_for(self, account_id):
        return [t for t in self.transactions.values() if t.account_id == account_id]
