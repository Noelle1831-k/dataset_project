"""Domain entities, integer limits and state cloning for the simulator."""

from dataclasses import dataclass, field, replace

CAPITAL_MAX = 10**15
PRICE_MAX = 10**6
STOCK_MAX = 10**5
REPUTATION_MAX = 10000
PRODUCT_MAX = 200
SKU_ORDER = str.lower

STATUS_OK = "OK"
STATUS_ERROR = "ERR"


class DomainError(Exception):
    """A domain invariant violation carrying a public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Product:
    """A listed retail item with inventory and lifetime sales counters."""

    sku: str
    price: int
    cost: int
    stock: int
    sold: int = 0
    revenue: int = 0
    margin: int = 0

    def clone(self):
        """Return an independent copy suitable for an undo snapshot."""
        return replace(self)


@dataclass
class StoreState:
    """All mutable game state, kept as plain integers for exact parity."""

    capital: int = 0
    reputation: int = 0
    tick: int = 0
    initialized: bool = False
    products: dict = field(default_factory=dict)

    def clone(self):
        """Deep-copy the state without relying on reflection or serializers."""
        return StoreState(
            capital=self.capital,
            reputation=self.reputation,
            tick=self.tick,
            initialized=self.initialized,
            products={sku: item.clone() for sku, item in self.products.items()},
        )


def clamp(value, low, high):
    """Clamp an integer to an inclusive interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def inventory_value(products):
    """Sum remaining stock at its acquisition cost."""
    total = 0
    for item in products.values():
        total += item.stock * item.cost
    return total


def equity_value(state):
    """Return capital plus inventory at cost."""
    return state.capital + inventory_value(state.products)


def build_product(sku, price, cost, stock):
    """Create a valid product after bounds have been checked by operations."""
    return Product(sku=sku, price=price, cost=cost, stock=stock)


def validate_bounds(price, cost, stock):
    """Raise a domain error when opening values fall outside supported limits."""
    if price < 1 or price > PRICE_MAX or cost < 0 or cost > PRICE_MAX:
        raise DomainError("ERR ARG")
    if stock < 0 or stock > STOCK_MAX:
        raise DomainError("ERR ARG")
