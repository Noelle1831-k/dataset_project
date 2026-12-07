"""Predicate filtering, range scans, sorting and top-product selection."""

from domain import DomainError
from lexer import LexError, decode_nonnegative

FILTER_FIELDS = (
    "min_price",
    "max_price",
    "min_stock",
    "max_stock",
    "sort",
    "limit",
)
SORT_MODES = ("sku", "price", "stock", "sold", "margin")


def _number(fields, name, default):
    if name not in fields:
        return default
    return decode_nonnegative(fields[name])


def parse_filter(fields):
    """Decode filter options and reject unknown fields or bad boundaries."""
    for key in fields:
        if key not in FILTER_FIELDS:
            raise LexError("ERR SYNTAX")
    low_price = _number(fields, "min_price", 0)
    high_price = _number(fields, "max_price", 10**15)
    low_stock = _number(fields, "min_stock", 0)
    high_stock = _number(fields, "max_stock", 10**15)
    if low_price > high_price or low_stock > high_stock:
        raise DomainError("ERR RANGE")
    mode = fields.get("sort", "sku").lower()
    if mode not in SORT_MODES:
        raise DomainError("ERR ARG")
    limit = _number(fields, "limit", 10)
    if limit < 1 or limit > 100:
        raise DomainError("ERR ARG")
    return {
        "min_price": low_price,
        "max_price": high_price,
        "min_stock": low_stock,
        "max_stock": high_stock,
        "sort": mode,
        "limit": limit,
    }


def filter_products(state, criteria):
    """Scan the registry and return total matches plus a sorted page."""
    if not state.initialized:
        raise DomainError("ERR STATE")
    rows = []
    for item in state.products.values():
        if item.price < criteria["min_price"] or item.price > criteria["max_price"]:
            continue
        if item.stock < criteria["min_stock"] or item.stock > criteria["max_stock"]:
            continue
        rows.append(item)
    mode = criteria["sort"]
    if mode == "price":
        rows.sort(key=lambda item: (item.price, item.sku))
    elif mode == "stock":
        rows.sort(key=lambda item: (-item.stock, item.sku))
    elif mode == "sold":
        rows.sort(key=lambda item: (-item.sold, item.sku))
    elif mode == "margin":
        rows.sort(key=lambda item: (-item.margin, item.sku))
    else:
        rows.sort(key=lambda item: item.sku)
    return len(rows), rows[: criteria["limit"]]


def top_products(state, count):
    """Select the highest gross-margin products with SKU tie-breaking."""
    ranked = sorted(
        state.products.values(),
        key=lambda item: (-item.margin, -item.revenue, item.sku),
    )
    return ranked[:count]
