"""Predicate filtering and deterministic multi-key ordering for receipts."""
from lexer import InputError, check_fields, parse_category, parse_int, parse_order, parse_sort


def filter_receipts(receipts, fields):
    """Return filtered receipts, ordered with id ascending as final tie-break."""
    check_fields(fields, (), ("category", "min", "max", "sort", "order", "top"))
    category = parse_category(fields["category"]) if "category" in fields else None
    minimum = parse_int(fields["min"], 0, 100000000) if "min" in fields else 0
    maximum = parse_int(fields["max"], 0, 100000000) if "max" in fields else 100000000
    sort_key = parse_sort(fields.get("sort", "id"))
    order = parse_order(fields.get("order", "asc"))
    limit = parse_int(fields["top"], 0, 1000) if "top" in fields else None

    selected = []
    for receipt in receipts:
        if category is not None and receipt.category != category:
            continue
        if receipt.amount < minimum or receipt.amount > maximum:
            continue
        selected.append(receipt)

    descending = order == "desc"
    if sort_key == "id":
        selected.sort(key=lambda receipt: receipt.id, reverse=descending)
    else:
        selected.sort(key=lambda receipt: receipt.id)
        selected.sort(key=lambda receipt: getattr(receipt, sort_key), reverse=descending)
    if limit is not None:
        selected = selected[:limit]
    return selected
