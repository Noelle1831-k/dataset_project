"""Predicate scans, stable sorts, and leaderboard selection."""
from domain import INCOME


def filter_transactions(transactions, kind, low, high):
    """Select an inclusive amount window and apply canonical ordering."""
    rows = [t for t in transactions
            if (kind == "all" or t.kind == kind) and low <= t.amount <= high]
    rows.sort(key=lambda t: (-t.amount, t.txn_id))
    return rows


def rank_accounts(accounts, limit):
    """Rank by net descending, then account id ascending."""
    ordered = sorted(accounts, key=lambda a: (-a.net, a.account_id))
    return ordered[:limit]


def render_filter(rows):
    """Format filter detail rows with a stable signed delta."""
    lines = ["OK FILTER {}".format(len(rows))]
    for txn in rows:
        lines.append("TX {} {} {} {} {} {}".format(
            txn.txn_id, txn.account_id, txn.kind, txn.amount,
            txn.category, txn.delta))
    return lines


def income_total(transactions):
    """Small reusable aggregate used by report validation."""
    total = 0
    for txn in transactions:
        if txn.kind == INCOME:
            total += txn.amount
    return total
