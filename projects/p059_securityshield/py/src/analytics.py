"""Aggregate fleet statistics with integer-only mean and lower median."""

import ranking
import store


def fleet_totals(state):
    devs = state["devices"]
    vulns = state["vulns"]
    opens = 0
    patched = 0
    blocked = 0
    for vuln in vulns:
        if vuln["patched"]:
            patched += 1
        else:
            opens += 1
    for att in state["attempts"]:
        if att["verdict"] == "BLOCK":
            blocked += 1
    return len(devs), len(vulns), opens, patched, blocked


def score_vector(state):
    values = [ranking.score_device(state, dev) for dev in state["devices"]]
    values.sort()
    return values


def median_lower(values):
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def top_device(state):
    pairs = ranking.score_all(state)
    if not pairs:
        return "-"
    pairs.sort(key=ranking.order_key)
    return pairs[0][0]


def render_stats(state):
    n_dev, n_vuln, opens, patched, blocked = fleet_totals(state)
    values = score_vector(state)
    total = sum(values)
    if n_dev > 0:
        mean = total // n_dev
    else:
        mean = 0
    median = median_lower(values)
    parts = [
        "STATS",
        "dev=" + str(n_dev),
        "vuln=" + str(n_vuln),
        "open=" + str(opens),
        "patched=" + str(patched),
        "blocked=" + str(blocked),
        "total=" + str(total),
        "mean=" + str(mean),
        "median=" + str(median),
        "top=" + top_device(state),
    ]
    return [" ".join(parts)]
