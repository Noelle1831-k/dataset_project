"""Financial domain entities and invariant-preserving builders."""
from dataclasses import dataclass
from lexer import valid_ident, valid_label, normalize_kind, parse_int, MAX_AMOUNT

INCOME = "income"
EXPENSE = "expense"
KINDS = (INCOME, EXPENSE)


@dataclass
class Account:
    account_id: str
    name: str
    income: int = 0
    expense: int = 0

    @property
    def net(self):
        return self.income - self.expense


@dataclass
class Transaction:
    txn_id: str
    account_id: str
    amount: int
    category: str
    kind: str

    @property
    def delta(self):
        return self.amount if self.kind == INCOME else -self.amount


def make_account(account_id, name):
    """Build a validated account or return (None, error code)."""
    if not valid_ident(account_id):
        return None, "BAD_ARG"
    if not valid_label(name):
        return None, "BAD_ARG"
    return Account(account_id, name), None


def make_transaction(txn_id, account_id, amount_text, category, kind_text):
    """Build a validated transaction, normalizing kind to lower case."""
    amount = parse_int(amount_text, 1, MAX_AMOUNT)
    kind = normalize_kind(kind_text)
    if not valid_ident(txn_id) or not valid_ident(account_id):
        return None, "BAD_ARG"
    if amount is None:
        return None, "BAD_AMOUNT"
    if not valid_label(category):
        return None, "BAD_ARG"
    if kind is None:
        return None, "BAD_KIND"
    return Transaction(txn_id, account_id, amount, category.lower(), kind), None
