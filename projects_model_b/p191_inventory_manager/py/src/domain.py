"""Inventory entities, status constants and invariant helpers."""

from dataclasses import dataclass

SKU_MAX = 32
STATUS_OUT = "OUT"
STATUS_LOW = "LOW"
STATUS_OK = "OK"
MAX_MONEY = 10**9
MAX_UNITS = 10**6


class DomainError(Exception):
    """Domain rejection carrying a stable public code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Item:
    sku: str
    price: int
    unit_cost: int
    reorder: int
    stock: int = 0
    received: int = 0
    sold: int = 0
    stockouts: int = 0

    def clone(self):
        """Return an independent snapshot used by the journal."""
        return Item(self.sku, self.price, self.unit_cost, self.reorder,
                    self.stock, self.received, self.sold, self.stockouts)

    def value(self):
        """Inventory value at floor-average unit cost."""
        return self.stock * self.unit_cost


def validate_sku(sku):
    """Validate the compact product identifier grammar."""
    if sku is None or len(sku) < 1 or len(sku) > SKU_MAX:
        raise DomainError("ARG")
    for ch in sku:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            raise DomainError("ARG")
    return sku


def build_item(sku, price, cost, reorder):
    """Construct a registered product after checking non-negative fields."""
    validate_sku(sku)
    if price < 0 or cost < 0 or reorder < 0:
        raise DomainError("ARG")
    return Item(sku, price, cost, reorder)


def stock_status(item):
    """Classify stock using the game's exact threshold rules."""
    if item.stock == 0:
        return STATUS_OUT
    if item.stock <= item.reorder:
        return STATUS_LOW
    return STATUS_OK


def weighted_cost(stock, old_cost, qty, incoming_cost):
    """Return the floor-average unit cost after a receipt."""
    total_units = stock + qty
    if total_units == 0:
        return 0
    return (stock * old_cost + qty * incoming_cost) // total_units
