"""Statistical rollups and deterministic basis-point scores."""


def service_score(item):
    """Service level as filled units per hundred of demand."""
    if item.received <= 0:
        return 0
    return item.sold * 10000 // item.received


def median_lower(values):
    """Return the lower median without introducing floating point."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile(values, pct):
    """Nearest-lower percentile selected by a floor index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * pct // 100
    return ordered[index]


def evaluate(registry, state):
    """Build the aggregate warehouse report as integer fields."""
    items = registry.sorted_items()
    stocks = [item.stock for item in items]
    units = sum(stocks)
    value = sum(item.value() for item in items)
    fill_bps = state.filled * 10000 // state.demand if state.demand else 0
    turnover = state.cogs * 10000 // value if value else 0
    return {
        "skus": len(items),
        "units": units,
        "value": value,
        "cash": state.cash,
        "revenue": state.revenue,
        "cogs": state.cogs,
        "profit": state.revenue - state.cogs,
        "demand": state.demand,
        "filled": state.filled,
        "stockouts": state.stockouts,
        "fill_bps": fill_bps,
        "turnover_bps": turnover,
        "avg_stock": units // len(items) if items else 0,
        "median_stock": median_lower(stocks),
        "p90_stock": percentile(stocks, 90),
        "low": registry.low_count(),
        "out": registry.out_count(),
    }


def report_line(summary):
    """Render the canonical aggregate report line."""
    keys = ("skus", "units", "value", "cash", "revenue", "cogs", "profit",
            "demand", "filled", "stockouts", "fill_bps", "turnover_bps",
            "avg_stock", "median_stock", "p90_stock", "low", "out")
    body = " ".join("%s=%d" % (key, summary[key]) for key in keys)
    return "REPORT " + body
