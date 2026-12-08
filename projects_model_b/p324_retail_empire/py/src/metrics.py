"""Statistical rollups and canonical report formatting."""
from domain import net_profit, stock_units


def store_line(store):
    """Canonical one-line store summary."""
    return (
        "STORE %s REGION=%s NET=%d CASH=%d REVENUE=%d UNITS=%d DAYS=%d STOCK=%d"
        % (store.sid, store.region, net_profit(store), store.cash, store.revenue,
           store.units, store.days, stock_units(store))
    )


def total_line(reg):
    """Canonical aggregate line for a collection of stores."""
    agg = reg.totals()
    return "TOTAL COUNT=%d NET=%d REVENUE=%d UNITS=%d STOCK=%d" % (
        agg["count"], agg["net"], agg["revenue"], agg["units"], agg["stock"])


def calculate_stats(reg):
    """Compute integer mean, median, p90, top and outlier count."""
    values = sorted(net_profit(store) for store in reg.ordered())
    count = len(values)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "top": 0, "outliers": 0}
    mean = sum(values) // count
    median = values[count // 2]
    if count % 2 == 0:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    p90 = values[(count - 1) * 9 // 10]
    top = values[-1]
    outliers = 0
    threshold = median * 2
    for value in values:
        if median > 0 and value > threshold:
            outliers += 1
    return {
        "count": count,
        "mean": mean,
        "median": median,
        "p90": p90,
        "top": top,
        "outliers": outliers,
    }


def stats_line(reg):
    """Render the STATS report payload."""
    stats = calculate_stats(reg)
    if stats["count"] == 0:
        return "STATS COUNT=0"
    return (
        "STATS COUNT=%d MEAN_NET=%d MEDIAN_NET=%d P90_NET=%d TOP_NET=%d OUTLIERS=%d"
        % (stats["count"], stats["mean"], stats["median"], stats["p90"],
           stats["top"], stats["outliers"])
    )
