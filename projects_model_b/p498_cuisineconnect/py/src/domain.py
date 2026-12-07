"""Menu and order entities with deterministic invariants."""
import re
from dataclasses import dataclass, replace

TAGS = frozenset({"vegan", "glutenfree", "spicy", "dairy", "nutfree", "keto"})
MODES = ("delivery", "pickup")
STATUSES = ("active", "cancelled")
LEADS = {"delivery": 15, "pickup": 10}
DELIVERY_FEE = 299
ID_PATTERN = re.compile(r"[A-Za-z0-9_-]{1,16}$")


class DomainError(Exception):
    """A stable domain-level rejection code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Dish:
    did: str
    rest: str
    price: int
    prep: int
    tags: tuple


@dataclass(frozen=True)
class Order:
    oid: str
    did: str
    qty: int
    mode: str
    slot: int
    note: str
    status: str = "active"


def validate_id(value, code="BAD_ID"):
    """Validate a compact external identifier."""
    if not ID_PATTERN.fullmatch(value):
        raise DomainError(code)
    return value


def normalize_tags(parts):
    """Canonicalize a comma list of dietary tags."""
    tags = set()
    for part in parts:
        tag = part.strip().lower()
        if tag not in TAGS:
            raise DomainError("BAD_TAG")
        tags.add(tag)
    return tuple(sorted(tags))


def build_dish(did, rest, price, prep, tag_parts):
    """Construct a validated menu record."""
    if not 0 <= price <= 1000000 or not 0 <= prep <= 240:
        raise DomainError("BAD_RANGE")
    return Dish(validate_id(did), validate_id(rest), price, prep, normalize_tags(tag_parts))


def check_slot(dish, mode, slot):
    """Enforce the restaurant's preparation lead window."""
    if mode not in MODES:
        raise DomainError("BAD_CHOICE")
    if not 0 <= slot <= 1440:
        raise DomainError("BAD_RANGE")
    if slot < dish.prep + LEADS[mode]:
        raise DomainError("SLOT_WINDOW")


def check_note(note):
    """Keep free-form communication notes line-safe and compact."""
    if note == "" or len(note) > 24 or re.fullmatch(r"[A-Za-z0-9_-]+$", note) is None:
        raise DomainError("BAD_NOTE")
    return note


def build_order(oid, dish, qty, mode, slot, note):
    """Construct a scheduled active order after policy checks."""
    if not 1 <= qty <= 9:
        raise DomainError("BAD_QTY")
    check_slot(dish, mode, slot)
    return Order(validate_id(oid), dish.did, qty, mode, slot, check_note(note))


def modify_order(order, dish, qty, mode, slot, note):
    """Compute a replacement order, preserving unspecified values."""
    if order.status != "active":
        raise DomainError("NOT_ACTIVE")
    updated = replace(order, qty=qty, mode=mode, slot=slot, note=note)
    return build_order(updated.oid, dish, qty, mode, slot, note)


def total_of(order, dish):
    """Order total in integer cents, including delivery fee."""
    fee = DELIVERY_FEE if order.mode == "delivery" else 0
    return dish.price * order.qty + fee
