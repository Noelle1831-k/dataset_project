"""Integer statistics and fixed-format report rendering."""


def trunc_div(numerator, denominator):
    """Divide integers with truncation toward zero, independent of Python //."""
    if denominator == 0:
        return 0
    sign = -1 if numerator < 0 else 1
    return sign * (abs(numerator) // abs(denominator))


def median_amount(transactions):
    """Return the integer median; even counts use floor of the middle pair."""
    values = sorted(t.amount for t in transactions)
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def top_category(transactions):
    """Largest category by total transaction amount, then lexical name."""
    totals = {}
    for txn in transactions:
        totals[txn.category] = totals.get(txn.category, 0) + txn.amount
    if not totals:
        return "-"
    return sorted(totals, key=lambda name: (-totals[name], name))[0]


def savings_bps(account):
    """Net/income ratio in basis points, truncated toward zero."""
    if account.income == 0:
        return 0
    return trunc_div(account.net * 10000, account.income)


def render_account_report(account, transactions):
    """Emit the single account report summary row."""
    return "OK REPORT {} {} {} {} {} {} {} {}".format(
        account.account_id, account.income, account.expense, account.net,
        len(transactions), median_amount(transactions), savings_bps(account),
        top_category(transactions))


def render_rankings(accounts):
    """Render a deterministic leaderboard block."""
    lines = ["OK TOP {}".format(len(accounts))]
    for position, account in enumerate(accounts, 1):
        lines.append("RANK {} {} {} {} {}".format(
            position, account.account_id, account.net,
            account.income, account.expense))
    return lines
