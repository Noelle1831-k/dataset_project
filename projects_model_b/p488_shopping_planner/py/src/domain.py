"""Domain item value object, limits, and invariant validation."""

from dataclasses import dataclass, replace
from lexer import LexError, allowed_keys, decode_int, field_token

QTY_MIN = 1
QTY_MAX = 999
CENTS_MAX = 99999
PRIORITY_MAX = 100
ADD_KEYS = ("id", "name", "cat", "qty", "cents", "priority")
UPDATE_KEYS = ("id", "qty", "cents", "priority")


@dataclass(frozen=True)
class Item:
    """An immutable shopping-list item."""
    id: str
    name: str
    cat: str
    qty: int
    cents: int
    priority: int

    def spend(self):
        return self.qty * self.cents

    def value(self):
        return self.qty * self.priority

    def efficiency(self):
        return (self.value() * 10000) // (self.spend() + 1)


def _bounded(value, low, high, default=None):
    """Validate an inclusive integer range with an optional default."""
    actual = default if value is None else value
    if actual < low or actual > high:
        raise LexError("ARG")
    return actual


def _required(pairs, keys):
    """Ensure every required field is present."""
    for key in keys:
        if key not in pairs:
            raise LexError("ARG")


def build_item(pairs):
    """Construct an item from a fully populated ADD command."""
    allowed_keys(pairs, ADD_KEYS)
    _required(pairs, ADD_KEYS)
    item_id = field_token(pairs, "id")
    if len(item_id) > 16:
        raise LexError("ARG")
    name = field_token(pairs, "name")
    cat = field_token(pairs, "cat")
    if len(name) > 20 or len(cat) > 16:
        raise LexError("ARG")
    qty = _bounded(decode_int(pairs, "qty"), QTY_MIN, QTY_MAX)
    cents = _bounded(decode_int(pairs, "cents"), 0, CENTS_MAX)
    priority = _bounded(decode_int(pairs, "priority"), 0, PRIORITY_MAX)
    return Item(item_id, name, cat, qty, cents, priority)


def update_item(item, pairs):
    """Apply a partial UPDATE and return a new immutable item."""
    allowed_keys(pairs, UPDATE_KEYS)
    if "id" not in pairs:
        raise LexError("ARG")
    if len(pairs) == 1:
        raise LexError("ARG")
    qty = _bounded(decode_int(pairs, "qty"), QTY_MIN, QTY_MAX, item.qty)
    cents = _bounded(decode_int(pairs, "cents"), 0, CENTS_MAX, item.cents)
    priority = _bounded(
        decode_int(pairs, "priority"), 0, PRIORITY_MAX, item.priority
    )
    return replace(item, qty=qty, cents=cents, priority=priority)


def require_id(pairs):
    """Read the mandatory item id field after caller key validation."""
    return field_token(pairs, "id")
