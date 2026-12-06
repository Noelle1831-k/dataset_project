"""Read-side predicates: category scans, keyword search and offer listings."""

import store


def in_category(product, category):
    return category == "*" or product["category"] == category


def is_visible(product):
    return product["stock"] > 0


def eligible(state, category):
    """Visible products of a category, independent of any output ordering."""
    pool = []
    for product in state["products"].values():
        if in_category(product, category) and is_visible(product):
            pool.append(product)
    return pool


def search(state, keyword):
    """Case-insensitive substring match on the product name."""
    needle = keyword.lower()
    pool = []
    for product in state["products"].values():
        if is_visible(product) and needle in product["name"].lower():
            pool.append(product)
    return pool


def filter_range(state, category, min_price, max_price, min_rating):
    pool = []
    for product in eligible(state, category):
        best = store.best_price(product)
        rating = store.effective_rating(product)
        if best < min_price or best > max_price:
            continue
        if rating < min_rating:
            continue
        pool.append(product)
    return pool


def offer_rows(product):
    """Base retailer plus every competing retailer, sorted price then name."""
    rows = [("RET", product["price"])]
    for retailer, price in product["offers"].items():
        rows.append((retailer, price))
    rows.sort(key=lambda row: (row[1], row[0]))
    return rows


def total_offers(state, category):
    total = 0
    for product in eligible(state, category):
        total += store.offer_count(product)
    return total
