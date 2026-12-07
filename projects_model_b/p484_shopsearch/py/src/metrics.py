"""Integer-only catalog statistics and fixed report formatting."""


def median(values):
    """Return the lower middle for even counts using integer arithmetic."""
    values = sorted(values)
    size = len(values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile for a positive integer percentage."""
    values = sorted(values)
    if not values:
        return 0
    rank = (percent * len(values) + 99) // 100
    index = min(max(rank - 1, 0), len(values) - 1)
    return values[index]


def compute_metrics(products):
    """Build the fixed statistical rollup dictionary in integer units."""
    prices = [item.price for item in products]
    ratings = [item.rating for item in products]
    count = len(products)
    in_stock = sum(1 for item in products if item.stock > 0)
    total_value = sum(item.price * item.stock for item in products)
    return {
        "count": count,
        "in_stock": in_stock,
        "out_of_stock": count - in_stock,
        "avg_price": sum(prices) // count if count else 0,
        "median_price": median(prices),
        "p90_price": percentile(prices, 90),
        "avg_rating": sum(ratings) // count if count else 0,
        "total_value": total_value,
    }


def render_report(products):
    """Render report keys in their documented stable order."""
    values = compute_metrics(products)
    keys = (
        "count", "in_stock", "out_of_stock", "avg_price", "median_price",
        "p90_price", "avg_rating", "total_value",
    )
    labels = {
        "count": "COUNT", "in_stock": "IN_STOCK", "out_of_stock": "OUT_OF_STOCK",
        "avg_price": "AVG_PRICE", "median_price": "MEDIAN_PRICE",
        "p90_price": "P90_PRICE", "avg_rating": "AVG_RATING",
        "total_value": "TOTAL_VALUE",
    }
    return ["%s %d" % (labels[key], values[key]) for key in keys]
