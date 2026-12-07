"""Predicate filtering, stable multi-key sorting and top-K scans."""


def scan_catalog(products, sold_by_sku, min_price, max_price, sort_key, order, limit):
    """Return pre-limit match count and the requested sorted page."""
    rows = []
    for product in products:
        if product.price < min_price or product.price > max_price:
            continue
        rows.append({
            "sku": product.sku,
            "price": product.price,
            "stock": product.qty,
            "sold": sold_by_sku.get(product.sku, 0),
        })
    count = len(rows)
    if sort_key == "sku":
        rows.sort(key=lambda row: row["sku"], reverse=(order == "desc"))
    else:
        rows.sort(key=lambda row: sort_key_for_row(row, sort_key, order))
    return count, rows[:limit]


def sort_key_for_row(row, sort_key, order):
    """Build a deterministic primary/secondary key; SKU ties stay ascending."""
    primary = row[sort_key]
    if order == "desc":
        primary = -primary
    return primary, row["sku"]
