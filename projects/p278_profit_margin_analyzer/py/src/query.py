"""Category filtering, deterministic id ordering, and LIST rendering."""


def select_products(store, category=None):
    items = store.values()
    if category is not None:
        items = [item for item in items if item.category == category]
    items.sort(key=lambda item: item.pid)
    return items


def format_item(product):
    return "ITEM " + " ".join([
        product.pid,
        product.name,
        str(product.revenue),
        str(product.cost),
        str(product.profit()),
        str(product.margin()),
        product.category,
    ])


def list_products(store, category=None):
    items = select_products(store, category)
    lines = ["OK LIST " + str(len(items))]
    for product in items:
        lines.append(format_item(product))
    return lines
