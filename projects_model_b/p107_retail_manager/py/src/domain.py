"""Retail entities, limits, state cloning and domain exceptions."""

MAX_CASH = 1000000000
MAX_CAPACITY = 100000
MAX_STAFF = 100
MAX_SKU_QTY = 10000
MAX_UNIT_VALUE = 100000
MAX_DEMAND = 10000
MAX_MARKETING = 10000


class DomainError(Exception):
    """A policy failure that maps directly to an ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Product:
    """One catalog item with inventory and pricing attributes."""

    __slots__ = ("sku", "qty", "cost", "price")

    def __init__(self, sku, qty, cost, price):
        self.sku = sku
        self.qty = qty
        self.cost = cost
        self.price = price

    def clone(self):
        """Return an independent copy suitable for journal snapshots."""
        return Product(self.sku, self.qty, self.cost, self.price)


class StoreState:
    """Mutable retail state, including cumulative simulation totals."""

    def __init__(self, cash=0, capacity=0, staff=0):
        self.ready = False
        self.cash = cash
        self.capacity = capacity
        self.staff = staff
        self.day = 0
        self.revenue = 0
        self.expense = 0
        self.units_sold = 0
        self.sold_by_sku = {}

    def clone(self):
        """Deep-copy state so later mutations cannot rewrite history."""
        other = StoreState(self.cash, self.capacity, self.staff)
        other.ready = self.ready
        other.day = self.day
        other.revenue = self.revenue
        other.expense = self.expense
        other.units_sold = self.units_sold
        other.sold_by_sku = dict(self.sold_by_sku)
        return other

    def profit(self):
        """Return accumulated all-time profit in integer money units."""
        return self.revenue - self.expense


def valid_sku(value):
    """Accept short lowercase catalog keys made of letters, digits, underscore."""
    if not value or len(value) > 16:
        return False
    return all(ch.isalnum() or ch == "_" for ch in value)


def trunc_div(numerator, denominator):
    """Divide toward zero, avoiding Python floor-division sign differences."""
    if denominator <= 0:
        return 0
    if numerator < 0:
        return -((-numerator) // denominator)
    return numerator // denominator
