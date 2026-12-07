"""Deterministic multi-key product ranking."""


def profit_of(product):
    return product["revenue"] - product["cost"] * product["sold"]


def rank_key(product):
    return (-profit_of(product), -product["sold"], product["id"])


def top_products(store, limit, category="*"):
    candidates = []
    index = 0
    while index < len(store["products"]):
        product = store["products"][index]
        if category == "*" or product["category"] == category:
            candidates.append(product)
        index += 1
    candidates.sort(key=rank_key)
    result = []
    for product in candidates:
        if len(result) >= limit:
            break
        result.append((product, profit_of(product)))
    return result
