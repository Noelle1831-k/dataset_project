from dataclasses import dataclass, field

PLANS = ("BASIC", "PLUS", "FAMILY")
PLAN_CAPACITY = {"BASIC": 2, "PLUS": 4, "FAMILY": 6}
PLAN_BUDGET = {"BASIC": 6000, "PLUS": 12000, "FAMILY": 18000}
PLAN_FEE = {"BASIC": 499, "PLUS": 299, "FAMILY": 0}
STATUS_ACTIVE = "ACTIVE"


class DomainError(Exception):
    """A recoverable protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Item:
    item_id: str
    restaurant: str
    price: int
    prep: int
    slots: int


@dataclass
class Subscriber:
    uid: str
    plan: str
    zipcode: int
    version: int = 1
    day: int = -1
    window: int = -1
    status: str = STATUS_ACTIVE
    selections: dict = field(default_factory=dict)


def new_item(item_id, restaurant, price, prep, slots):
    """Build a validated menu item entity."""
    return Item(item_id, restaurant, price, prep, slots)


def new_subscriber(uid, plan, zipcode):
    """Build a fresh active subscriber with an empty basket."""
    return Subscriber(uid=uid, plan=plan, zipcode=zipcode)


def plan_capacity(plan):
    return PLAN_CAPACITY[plan]


def plan_budget(plan):
    return PLAN_BUDGET[plan]


def delivery_fee(plan):
    return PLAN_FEE[plan]


def basket_totals(selections, menu):
    """Return (meal units, subtotal cents) without trusting stored money."""
    meals = 0
    subtotal = 0
    for item_id, qty in selections.items():
        item = menu.get(item_id)
        if item is not None:
            meals += qty
            subtotal += item.price * qty
    return meals, subtotal
