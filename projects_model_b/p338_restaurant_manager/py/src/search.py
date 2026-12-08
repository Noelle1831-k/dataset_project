"""Predicate filters, stable multi-key ranking and top-K selection."""
from lexer import LexError

TOP_KEYS = ("profit", "revenue", "sold", "quality", "price")


def menu_value(item, key):
    if key == "profit":
        return item.revenue - item.food_cost
    if key == "revenue":
        return item.revenue
    if key == "sold":
        return item.sold
    if key == "quality":
        return item.quality
    if key == "price":
        return item.price
    raise LexError("BAD_ARG")


def top_menu(menu, key, limit):
    if key not in TOP_KEYS or limit < 1:
        raise LexError("BAD_ARG")
    ranked = sorted(menu, key=lambda item: (-menu_value(item, key), item.id))
    return [(item.id, menu_value(item, key)) for item in ranked[:limit]]


def filter_menu(menu, low, high):
    if low > high:
        raise LexError("RANGE")
    return sorted(item.id for item in menu if low <= item.price <= high)


def filter_staff(staff, low, high):
    if low > high:
        raise LexError("RANGE")
    return sorted(item.id for item in staff if low <= item.skill <= high)
