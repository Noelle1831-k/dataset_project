"""MenuExpress entities, status policies, and exact quote arithmetic."""
from dataclasses import dataclass, field

STATUSES = ("DRAFT", "SCHEDULED", "CONFIRMED", "CANCELLED")
MODES = ("delivery", "pickup")
SORTS = ("total", "eta", "id")


@dataclass
class Restaurant:
    rid: str
    name: str
    fee_cents: int
    min_cents: int
    eta_min: int


@dataclass
class Dish:
    did: str
    rid: str
    name: str
    price_cents: int
    prep_min: int


@dataclass
class Menu:
    mid: str
    rid: str
    dish_ids: list
    mode: str
    subtotal_cents: int
    fee_cents: int
    total_cents: int
    eta_min: int
    status: str = "DRAFT"
    slot: int = -1


def make_restaurant(rid, name, fee, minimum, eta):
    """Build a validated restaurant record."""
    return Restaurant(rid, name, fee, minimum, eta)


def make_dish(did, rid, name, price, prep):
    """Build a validated dish record."""
    return Dish(did, rid, name, price, prep)


def make_menu(mid, rid, dish_ids, mode, quote):
    """Build a DRAFT menu from a computed quote tuple."""
    subtotal, fee, total, eta = quote
    return Menu(mid, rid, list(dish_ids), mode, subtotal, fee, total, eta)


def clone_menu(menu):
    """Return an independent copy used by journal undo records."""
    return Menu(menu.mid, menu.rid, list(menu.dish_ids), menu.mode,
                menu.subtotal_cents, menu.fee_cents, menu.total_cents,
                menu.eta_min, menu.status, menu.slot)


def quote_build(restaurant, dishes, mode):
    """Compute subtotal, fee, total and ETA with integer arithmetic."""
    subtotal = sum(dish.price_cents for dish in dishes)
    fee = 0 if mode == "pickup" else restaurant.fee_cents
    travel = 10 if mode == "delivery" else 0
    eta = restaurant.eta_min + max(dish.prep_min for dish in dishes) + travel
    return subtotal, fee, subtotal + fee, eta


def transition_allowed(current, target):
    """Return whether the order status policy permits the requested move."""
    if target == "SCHEDULED":
        return current == "DRAFT"
    if target == "CONFIRMED":
        return current == "SCHEDULED"
    if target == "CANCELLED":
        return current in ("DRAFT", "SCHEDULED", "CONFIRMED")
    return False
