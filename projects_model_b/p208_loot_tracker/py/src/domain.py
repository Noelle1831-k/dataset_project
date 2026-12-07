"""Loot domain entities, category vocabulary and invariant checks."""

from lexer import LexError, decode_enum, decode_id, decode_int, require_keys

CAPACITY = 64
QTY_MIN = 1
QTY_MAX = 999
VALUE_MIN = 1
VALUE_MAX = 100000
EXPIRES_MAX = 1000000
CLOCK_MAX = 1000000

CATEGORIES = ("WEAPON", "ARMOR", "POTION", "MATERIAL", "QUEST", "MISC")
STATUS_ACTIVE = "ACTIVE"
STATUS_EXPIRED = "EXPIRED"
PATCH_KEYS = ("qty", "value", "expires")


class Item:
    """One tracked inventory stack with an immutable identity."""

    __slots__ = ("item_id", "category", "qty", "value", "expires", "seq")

    def __init__(self, item_id, category, qty, value, expires, seq):
        self.item_id = item_id
        self.category = category
        self.qty = qty
        self.value = value
        self.expires = expires
        self.seq = seq

    def clone(self):
        """Return an independent copy used for journal before-images."""
        return Item(self.item_id, self.category, self.qty, self.value,
                    self.expires, self.seq)

    def total(self):
        """Stack worth: unit value times quantity."""
        return self.qty * self.value

    def describe(self, clock):
        """Canonical single-line rendering shared with INSPECT."""
        return "id=%s cat=%s qty=%d value=%d expires=%d status=%s" % (
            self.item_id, self.category, self.qty, self.value,
            self.expires, status_of(self, clock))


def status_of(item, clock):
    """Derived freshness label; never stored on the entity."""
    if item.expires != 0 and item.expires <= clock:
        return STATUS_EXPIRED
    return STATUS_ACTIVE


def build_item(pairs, seq):
    """Construct an item from a REGISTER payload, validating every field."""
    require_keys(pairs, ("id", "cat", "qty", "value"))
    for key in pairs:
        if key not in ("id", "cat", "qty", "value", "expires"):
            raise LexError("BAD_ARG")
    item_id = decode_id(pairs["id"])
    category = decode_enum(pairs["cat"], CATEGORIES)
    qty = decode_int(pairs["qty"], QTY_MIN, QTY_MAX)
    value = decode_int(pairs["value"], VALUE_MIN, VALUE_MAX)
    expires = 0
    if "expires" in pairs:
        expires = decode_int(pairs["expires"], 0, EXPIRES_MAX)
    return Item(item_id, category, qty, value, expires, seq)


def validate_patch(pairs):
    """Validate UPDATE fields, returning the decoded patch dictionary."""
    if "id" not in pairs:
        raise LexError("SYNTAX")
    for key in pairs:
        if key != "id" and key not in PATCH_KEYS:
            raise LexError("BAD_ARG")
    patch = {}
    if "qty" in pairs:
        patch["qty"] = decode_int(pairs["qty"], QTY_MIN, QTY_MAX)
    if "value" in pairs:
        patch["value"] = decode_int(pairs["value"], VALUE_MIN, VALUE_MAX)
    if "expires" in pairs:
        patch["expires"] = decode_int(pairs["expires"], 0, EXPIRES_MAX)
    if not patch:
        raise LexError("SYNTAX")
    return patch
