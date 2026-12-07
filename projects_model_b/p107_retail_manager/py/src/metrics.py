"""Integer statistical rollups and canonical report renderers."""

from domain import trunc_div


def compute_report(state, registry):
    """Build all report counters without mutating the store."""
    products = registry.products()
    prices = sorted(product.price for product in products)
    if not prices:
        median = 0
    elif len(prices) % 2:
        median = prices[len(prices) // 2]
    else:
        middle = len(prices) // 2
        median = (prices[middle - 1] + prices[middle]) // 2
    profit = state.profit()
    margin = 0
    if state.revenue > 0:
        margin = trunc_div(profit * 10000, state.revenue)
    best_sku = "-"
    best_units = 0
    for sku, units in state.sold_by_sku.items():
        if units > best_units or (units == best_units and units > 0 and sku < best_sku):
            best_sku, best_units = sku, units
    return {
        "day": state.day,
        "cash": state.cash,
        "stock": registry.total_stock(),
        "revenue": state.revenue,
        "profit": profit,
        "margin": margin,
        "sold": state.units_sold,
        "median": median,
        "top": best_sku,
    }


def render_report(state, registry):
    """Render the single-line REPORT record."""
    report = compute_report(state, registry)
    return "REPORT day=%d cash=%d stock=%d revenue=%d profit=%d margin_bps=%d sold=%d median_price=%d top_sku=%s" % (
        report["day"], report["cash"], report["stock"], report["revenue"], report["profit"],
        report["margin"], report["sold"], report["median"], report["top"])


def render_filter(rows, count):
    """Render a filter header followed by one ITEM line per row."""
    lines = ["FILTER count=%d" % count]
    for row in rows:
        lines.append("ITEM sku=%s price=%d stock=%d sold=%d" % (
            row["sku"], row["price"], row["stock"], row["sold"]))
    return lines
