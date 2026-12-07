"""Deterministic multi-key ranking of product lines."""


def sort_key(product):
    return (-product.revenue, -product.sold, product.sku)


def rank_products(products, limit):
    ordered = sorted(products, key=sort_key)
    if limit > 0 and limit < len(ordered):
        ordered = ordered[:limit]
    if not ordered:
        return ["RANK EMPTY"]
    lines = []
    place = 1
    for product in ordered:
        lines.append("RANK %d %d %s %d %d" % (
            place, product.sku, product.name, product.revenue, product.sold))
        place += 1
    return lines


def leader(products):
    if not products:
        return None
    best = products[0]
    for product in products[1:]:
        if product.revenue > best.revenue:
            best = product
        elif product.revenue == best.revenue and product.sku < best.sku:
            best = product
    return best
