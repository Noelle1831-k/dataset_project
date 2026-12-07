"""Shape entities, fixed vocabularies and integer-grid invariants."""
from lexer import LexError, ensure_keys, read_enum, read_id, read_int

KINDS = ("RECT", "CIRCLE", "TRI", "POLY")
TINTS = ("RED", "BLUE", "GREEN", "GOLD", "GRAY")
DEFINE_KEYS = {"id", "kind", "x", "y", "w", "h", "layer", "tint"}
UPDATE_KEYS = {"id", "kind", "x", "y", "w", "h", "layer", "tint"}
X_LIMIT = 10000
SIZE_LIMIT = 10000


class Shape:
    """Immutable-at-the-API value object for one composition element."""

    def __init__(self, ident, kind, x, y, w, h, layer, tint):
        self.id = ident
        self.kind = kind
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.layer = layer
        self.tint = tint

    def area(self):
        """Return the deterministic integer-grid area estimate."""
        cell = self.w * self.h
        if self.kind == "TRI":
            return cell // 2
        if self.kind == "CIRCLE":
            return (3 * cell) // 4
        if self.kind == "POLY":
            return (4 * cell) // 5
        return cell

    def clone(self):
        """Copy a shape before a journal snapshot."""
        return Shape(self.id, self.kind, self.x, self.y, self.w, self.h,
                     self.layer, self.tint)


def _geometry(kind, x, y, w, h, layer):
    if kind not in KINDS:
        raise LexError("BAD_ARG")
    if x < -X_LIMIT or x > X_LIMIT or y < -X_LIMIT or y > X_LIMIT:
        raise LexError("RANGE")
    if w < 1 or w > SIZE_LIMIT or h < 1 or h > SIZE_LIMIT:
        raise LexError("RANGE")
    if layer < 0 or layer > 9:
        raise LexError("RANGE")


def build_shape(pairs):
    """Build a new shape from a DEFINE argument map."""
    ensure_keys(pairs, DEFINE_KEYS)
    ident = read_id(pairs)
    kind = read_enum(pairs, "kind", KINDS, required=True)
    x = read_int(pairs, "x", default=0, low=-X_LIMIT, high=X_LIMIT)
    y = read_int(pairs, "y", default=0, low=-X_LIMIT, high=X_LIMIT)
    w = read_int(pairs, "w", required=True, low=1, high=SIZE_LIMIT)
    h = read_int(pairs, "h", required=True, low=1, high=SIZE_LIMIT)
    layer = read_int(pairs, "layer", default=0, low=0, high=9)
    tint = read_enum(pairs, "tint", TINTS, default="GRAY")
    _geometry(kind, x, y, w, h, layer)
    return Shape(ident, kind, x, y, w, h, layer, tint)


def merge_shape(shape, pairs):
    """Apply a sparse UPDATE map and return a fresh shape value."""
    ensure_keys(pairs, UPDATE_KEYS)
    if not pairs:
        raise LexError("BAD_ARG")
    ident = read_id(pairs, "id")
    if ident != shape.id:
        raise LexError("BAD_ARG")
    kind = read_enum(pairs, "kind", KINDS, default=shape.kind)
    x = read_int(pairs, "x", default=shape.x, low=-X_LIMIT, high=X_LIMIT)
    y = read_int(pairs, "y", default=shape.y, low=-X_LIMIT, high=X_LIMIT)
    w = read_int(pairs, "w", default=shape.w, low=1, high=SIZE_LIMIT)
    h = read_int(pairs, "h", default=shape.h, low=1, high=SIZE_LIMIT)
    layer = read_int(pairs, "layer", default=shape.layer, low=0, high=9)
    tint = read_enum(pairs, "tint", TINTS, default=shape.tint)
    _geometry(kind, x, y, w, h, layer)
    return Shape(shape.id, kind, x, y, w, h, layer, tint)
