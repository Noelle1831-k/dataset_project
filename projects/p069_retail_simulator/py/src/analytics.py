"""Aggregate statistics and deterministic report formatting."""

from store import product_profit
from ranking import top_products


def median_price(products):
    if len(products) == 0:
        return 0
    prices = []
    for product in products:
        prices.append(product["price"])
    prices.sort()
    middle = len(prices) // 2
    if len(prices) % 2 == 1:
        return prices[middle]
    a = prices[middle - 1]
    b = prices[middle]
    return (a + b) // 2


def aggregate(store):
    products = store["products"]
    total_stock = 0
    total_sold = 0
    total_revenue = 0
    total_profit = 0
    total_price = 0
    for product in products:
        total_stock += product["stock"]
        total_sold += product["sold"]
        total_revenue += product["revenue"]
        total_profit += product_profit(product)
        total_price += product["price"]
    mean_price = 0
    if len(products) > 0:
        mean_price = total_price // len(products)
    ranked = top_products(store, 1)
    top = ranked[0][0]["id"] if len(ranked) > 0 else "-"
    return {
        "products": len(products),
        "stock": total_stock,
        "sold": total_sold,
        "revenue": total_revenue,
        "profit": total_profit,
        "cash": store["cash"],
        "fees": store["fees"],
        "mean_price": mean_price,
        "median_price": median_price(products),
        "top": top,
    }


def format_stats(store):
    data = aggregate(store)
    return (
        "STATS products={0} stock={1} sold={2} revenue={3} profit={4} "
        "cash={5} fees={6} mean_price={7} median_price={8} top={9}"
    ).format(
        data["products"], data["stock"], data["sold"], data["revenue"],
        data["profit"], data["cash"], data["fees"], data["mean_price"],
        data["median_price"], data["top"],
    )
