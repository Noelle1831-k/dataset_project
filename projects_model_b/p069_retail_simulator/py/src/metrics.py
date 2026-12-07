"""Statistical rollups and canonical output line formatters."""


def trunc_div(value, divisor):
    """Divide toward zero to preserve signed parity across languages."""
    if value >= 0:
        return value // divisor
    return -((-value) // divisor)


def _median(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def calculate_kpis(state):
    """Compute floor-rounded price, stock, sales and margin statistics."""
    products = list(state.products.values())
    count = len(products)
    total_price = 0
    total_stock = 0
    total_revenue = 0
    total_margin = 0
    total_sold = 0
    prices = []
    for item in products:
        total_price += item.price
        total_stock += item.stock
        total_revenue += item.revenue
        total_margin += item.margin
        total_sold += item.sold
        prices.append(item.price)
    avg_price = 0 if count == 0 else total_price // count
    avg_stock = 0 if count == 0 else total_stock // count
    if total_revenue > 0:
        margin_bps = trunc_div(total_margin * 10000, total_revenue)
    else:
        margin_bps = 0
    return {
        "avg_price": avg_price,
        "median_price": _median(prices),
        "avg_stock": avg_stock,
        "margin_bps": margin_bps,
        "revenue": total_revenue,
        "margin": total_margin,
        "sold": total_sold,
    }


def render_filter(matched, rows):
    """Render a filter result and its product rows."""
    lines = ["FILTER matched={} shown={}".format(matched, len(rows))]
    for item in rows:
        lines.append(
            "PRODUCT sku={} price={} stock={} sold={} margin={}".format(
                item.sku, item.price, item.stock, item.sold, item.margin
            )
        )
    return lines


def render_report(summary, kpis, top):
    """Render the report header, KPI line and ranked product tail."""
    lines = [
        "REPORT tick={} products={} capital={} inventory={} equity={} "
        "revenue={} margin={} sold={} reputation={} history={}".format(
            summary["tick"],
            summary["products"],
            summary["capital"],
            summary["inventory"],
            summary["equity"],
            kpis["revenue"],
            kpis["margin"],
            kpis["sold"],
            summary["reputation"],
            summary["history"],
        ),
        "KPI avg_price={} median_price={} avg_stock={} margin_bps={}".format(
            kpis["avg_price"],
            kpis["median_price"],
            kpis["avg_stock"],
            kpis["margin_bps"],
        ),
    ]
    for index, item in enumerate(top, start=1):
        lines.append(
            "TOP rank={} sku={} margin={} revenue={}".format(
                index, item.sku, item.margin, item.revenue
            )
        )
    return lines
