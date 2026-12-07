"""Aggregate portfolio statistics and report formatting."""

from ranking import order_products
from store import margin_bp, trunc_div


def aggregate(store, category=None):
    items = order_products(store, category)
    total_revenue = 0
    total_cost = 0
    for item in items:
        total_revenue += item.revenue
        total_cost += item.cost
    total_profit = total_revenue - total_cost
    result = {
        "count": len(items),
        "revenue": total_revenue,
        "cost": total_cost,
        "profit": total_profit,
        "margin": margin_bp(total_revenue, total_cost),
        "avg_revenue": trunc_div(total_revenue, len(items)),
        "avg_cost": trunc_div(total_cost, len(items)),
        "avg_profit": trunc_div(total_profit, len(items)),
        "best": items[0].pid if items else "-",
        "worst": items[-1].pid if items else "-",
    }
    return result


def report_lines(store, category=None):
    stats = aggregate(store, category)
    summary = "OK REPORT " + " ".join([
        str(stats["count"]),
        str(stats["revenue"]),
        str(stats["cost"]),
        str(stats["profit"]),
        str(stats["margin"]),
    ])
    detail = "STATS " + " ".join([
        "avg_revenue=" + str(stats["avg_revenue"]),
        "avg_cost=" + str(stats["avg_cost"]),
        "avg_profit=" + str(stats["avg_profit"]),
        "best=" + stats["best"],
        "worst=" + stats["worst"],
    ])
    return [summary, detail]
