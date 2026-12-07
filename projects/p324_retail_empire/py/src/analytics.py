"""Aggregate reporting for the STATS command."""

from query import average_price, cogs_for, count_in_stock, inventory_value
from query import total_units
from ranking import leader


def summarize(store, products):
    sold = 0
    revenue = 0
    for product in products:
        sold += product.sold
        revenue += product.revenue
    cogs = cogs_for(products)
    gross = revenue - cogs
    net = gross - store.overhead_paid - store.marketing_spent
    return {
        "turns": store.turn,
        "cash": store.cash,
        "awareness": store.awareness,
        "products": len(products),
        "in_stock": count_in_stock(products),
        "stock": total_units(products),
        "sold": sold,
        "revenue": revenue,
        "cogs": cogs,
        "gross_profit": gross,
        "overhead": store.overhead_paid,
        "marketing": store.marketing_spent,
        "net": net,
        "inventory_value": inventory_value(products),
        "avg_price": average_price(products),
    }


def best_sku(products):
    champion = leader(products)
    if champion is None:
        return -1
    return champion.sku


STATS_ORDER = (
    "turns", "cash", "awareness", "products", "in_stock", "stock", "sold",
    "revenue", "cogs", "gross_profit", "overhead", "marketing", "net",
    "inventory_value", "avg_price", "best_sku",
)


def stats_lines(store, products):
    values = summarize(store, products)
    values["best_sku"] = best_sku(products)
    lines = []
    for key in STATS_ORDER:
        lines.append("STATS %s %d" % (key, values[key]))
    return lines
