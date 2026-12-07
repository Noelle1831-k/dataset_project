"""Stateful financial operations and command policy."""
from domain import make_account, make_transaction, valid_label
from lexer import parse_int, normalize_kind, command_arity
from journal import JournalLog
from search import filter_transactions, rank_accounts, render_filter
from metrics import render_account_report, render_rankings


class OperationEngine:
    """Applies mutations, records undo entries, and emits protocol rows."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def account(self, args):
        if not command_arity("ACCOUNT", len(args)):
            return ["ERR SYNTAX"]
        account, err = make_account(args[0], args[1])
        if err:
            return ["ERR " + err]
        if not self.registry.add_account(account):
            return ["ERR ACCOUNT_DUP"]
        self.journal.record("account", account.account_id)
        return ["OK ACCOUNT {} {}".format(account.account_id, account.name)]

    def record(self, args):
        if not command_arity("RECORD", len(args)):
            return ["ERR SYNTAX"]
        txn, err = make_transaction(*args)
        if err:
            return ["ERR " + err]
        if self.registry.account(txn.account_id) is None:
            return ["ERR ACCOUNT_NOT_FOUND"]
        if not self.registry.add_transaction(txn):
            return ["ERR TXN_DUP"]
        self.journal.record("record", txn.txn_id)
        balance = self.registry.account(txn.account_id).net
        return ["OK RECORD {} {} {}".format(txn.txn_id, txn.delta, balance)]

    def update(self, args):
        if not command_arity("UPDATE", len(args)):
            return ["ERR SYNTAX"]
        txn = self.registry.transaction(args[0])
        amount = parse_int(args[1], 1, 1_000_000_000)
        if amount is None:
            return ["ERR BAD_AMOUNT"]
        if not valid_label(args[2]):
            return ["ERR BAD_ARG"]
        if txn is None:
            return ["ERR TXN_NOT_FOUND"]
        old = (txn.amount, txn.category)
        self.journal.record("update", (txn.txn_id, old[0], old[1]))
        self.registry.revise_transaction(txn.txn_id, amount, args[2].lower())
        balance = self.registry.account(txn.account_id).net
        return ["OK UPDATE {} {} {}".format(txn.txn_id, txn.delta, balance)]

    def remove(self, args):
        if not command_arity("REMOVE", len(args)):
            return ["ERR SYNTAX"]
        txn = self.registry.transaction(args[0])
        if txn is None:
            return ["ERR TXN_NOT_FOUND"]
        self.journal.record("remove", txn)
        self.registry.remove_transaction(txn.txn_id)
        balance = self.registry.account(txn.account_id).net
        return ["OK REMOVE {} {}".format(txn.txn_id, balance)]

    def rollback(self, args):
        if not command_arity("ROLLBACK", len(args)):
            return ["ERR SYNTAX"]
        steps = parse_int(args[0], 1, 1_000_000_000)
        if steps is None:
            return ["ERR BAD_ARG"]
        if self.journal.depth() == 0:
            return ["ERR EMPTY_JOURNAL"]
        if steps > self.journal.depth():
            return ["ERR BAD_ARG"]
        remaining = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK {} {}".format(steps, remaining)]

    def filter(self, args):
        if not command_arity("FILTER", len(args)):
            return ["ERR SYNTAX"]
        account = self.registry.account(args[0])
        if account is None:
            return ["ERR ACCOUNT_NOT_FOUND"]
        kind = args[1].lower()
        if kind != "all":
            kind = normalize_kind(kind)
            if kind is None:
                return ["ERR BAD_KIND"]
        low = parse_int(args[2], 0, 1_000_000_000)
        high = parse_int(args[3], 0, 1_000_000_000)
        if low is None or high is None or low > high:
            return ["ERR BAD_RANGE"]
        rows = filter_transactions(self.registry.txns_for(account.account_id),
                                   kind, low, high)
        return render_filter(rows)

    def report(self, args):
        if len(args) == 2 and args[0].lower() == "top":
            limit = parse_int(args[1], 1, 20)
            if limit is None:
                return ["ERR BAD_ARG"]
            leaders = rank_accounts(list(self.registry.accounts.values()), limit)
            return render_rankings(leaders)
        if len(args) != 1:
            return ["ERR SYNTAX"]
        account = self.registry.account(args[0])
        if account is None:
            return ["ERR ACCOUNT_NOT_FOUND"]
        txns = self.registry.txns_for(account.account_id)
        return [render_account_report(account, txns)]
