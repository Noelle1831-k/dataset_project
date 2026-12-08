"""Portfolio rollups and canonical stdout formatters."""

from domain import PRODUCT_ORDER, PRODUCTS, gain_of, invested, score_of


def weighted_yield(client):
    """Gain relative to budget in basis points, integer floor."""
    if client.budget == 0:
        return 0
    return gain_of(client) * 10000 // client.budget


def score_stats(clients):
    """Count, integer mean, lower median and maximum of scores."""
    values = [score_of(client) for client in clients]
    if not values:
        return {"count": 0, "mean": 0, "median": 0, "top": 0}
    values.sort()
    count = len(values)
    return {
        "count": count,
        "mean": sum(values) // count,
        "median": values[(count - 1) // 2],
        "top": values[-1],
    }


def render_client_line(client):
    """One FILTER row."""
    return "CLIENT {0} {1} {2} {3}".format(
        client.cid, client.risk, client.budget, score_of(client))


def render_report(client):
    """Complete multi-line REPORT block."""
    gain = gain_of(client)
    lines = [
        "REPORT client={0}".format(client.cid),
        "NAME {0}".format(client.name),
        "BUDGET {0}".format(client.budget),
        "INVESTED {0}".format(invested(client)),
        "FREE {0}".format(client.budget - invested(client)),
        "RISK {0}".format(client.risk),
        "GAIN {0}".format(gain),
        "YIELD_BPS {0}".format(weighted_yield(client)),
        "SCORE {0}".format(score_of(client)),
    ]
    for code in PRODUCT_ORDER:
        amount = client.allocations[code]
        if amount > 0:
            lines.append("ALLOC {0} {1} {2} {3}".format(
                code, amount, PRODUCTS[code][1], amount * PRODUCTS[code][1] // 10000))
    lines.append("END")
    return lines


def render_stats(stats):
    """Canonical one-line statistics summary."""
    return "STATS count={0} mean={1} median={2} top={3}".format(
        stats["count"], stats["mean"], stats["median"], stats["top"])
