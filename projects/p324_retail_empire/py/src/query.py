"""Read-only scans and predicate filters over the product index."""

from store import category_factor


def sorted_products(store):
    keys = []
    for sku in store.products:
        keys.append(sku)
    keys.sort()
    result = []
    for sku in keys:
        result.append(store.products[sku])
    return result


def by_category(store, category):
    result = []
    for product in sorted_products(store):
        if product.category == category:
            result.append(product)
    return result


def total_units(products):
    total = 0
    for product in products:
        total += product.stock
    return total


def count_in_stock(products):
    count = 0
    for product in products:
        if product.stock > 0:
            count += 1
    return count


def inventory_value(products):
    value = 0
    for product in products:
        value += product.cost * product.stock
    return value


def cogs_for(products):
    value = 0
    for product in products:
        value += product.cost * product.sold
    return value


def average_price(products):
    if not products:
        return 0
    total = 0
    for product in products:
        total += product.price
    return total // len(products)


def best_seller(products):
    if not products:
        return -1
    best = products[0]
    for product in products:
        if product.revenue > best.revenue:
            best = product
        elif product.revenue == best.revenue and product.sku < best.sku:
            best = product
    return best.sku
