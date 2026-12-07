"""Aggregate statistics over the live incident ledger."""

from parser import VALID_STATES


def _median(values):
    values.sort()
    n = len(values)
    if n % 2 == 1:
        return values[n // 2]
    return (values[n // 2 - 1] + values[n // 2]) // 2


def cmd_stats(store):
    n = len(store.items)
    if n == 0:
        return ["OK 0 0 0 0 0 0 0 0"]
    total = 0
    max_risk = 0
    risks = []
    counts = {state: 0 for state in VALID_STATES}
    for item in store.items:
        total += item.risk
        risks.append(item.risk)
        if item.risk > max_risk:
            max_risk = item.risk
        if item.state in counts:
            counts[item.state] += 1
    mean = total // n
    median = _median(risks)
    return ["OK %d %d %d %d %d %d %d %d" % (
        n, total, mean, median, max_risk,
        counts["OPEN"], counts["TRIAGED"], counts["CLOSED"])]
