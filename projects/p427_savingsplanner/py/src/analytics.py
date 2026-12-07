"""Aggregate statistics, progress ratios and report formatting."""

PROGRESS_CAP = 10000


def progress_bps(balance, target):
    """Capped basis-point progress, exact integer arithmetic."""
    if target <= 0:
        if balance > 0:
            return PROGRESS_CAP
        return 0
    raw = (balance * 10000) // target
    if raw > PROGRESS_CAP:
        return PROGRESS_CAP
    return raw


def report_lines(store):
    """Single aggregate line covering the whole portfolio."""
    accounts = store.count()
    total_balance, total_target = store.totals()
    met = 0
    sum_bps = 0
    for acc in store.accounts.values():
        sum_bps += progress_bps(acc["balance"], acc["target"])
        if acc["target"] > 0 and acc["balance"] >= acc["target"]:
            met += 1
    if accounts > 0:
        bps = sum_bps // accounts
    else:
        bps = 0
    line = (
        "REPORT accounts=" + str(accounts) + " balance=" + str(total_balance)
        + " target=" + str(total_target) + " met=" + str(met)
        + " bps=" + str(bps)
    )
    return [line]


def stats_lines(store):
    """Min/max/mean/median over account balances."""
    values = store.balances()
    n = len(values)
    if n == 0:
        return ["STATS n=0 min=0 max=0 mean=0 median=0"]
    total = 0
    for v in values:
        total += v
    mean = total // n
    mid = n // 2
    if n % 2 == 1:
        median = values[mid]
    else:
        median = (values[mid - 1] + values[mid]) // 2
    line = (
        "STATS n=" + str(n) + " min=" + str(values[0]) + " max="
        + str(values[n - 1]) + " mean=" + str(mean) + " median=" + str(median)
    )
    return [line]
