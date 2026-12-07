"""Shape entities, geometry invariants, and canonical type constants."""

from dataclasses import dataclass
from lexer import parse_int

RECT = "rect"
CIRCLE = "circle"
POLYGON = "polygon"
TYPES = (RECT, CIRCLE, POLYGON)
TINY_LIMIT = 100
LARGE_LIMIT = 2000000


@dataclass
class Shape:
    """Mutable registry entity; transforming methods live in the op engine."""
    ident: str
    kind: str
    x: int
    y: int
    w: int
    h: int
    r: int
    sides: int
    scale: int = 100
    rot: int = 0
    skew: int = 0
    distort: int = 0
    transforms: int = 0

    def clone(self):
        """Return an independent journal-safe copy."""
        return Shape(self.ident, self.kind, self.x, self.y, self.w, self.h,
                     self.r, self.sides, self.scale, self.rot, self.skew,
                     self.distort, self.transforms)

    def nominal_area(self):
        """Nominal integer footprint before the transform stack."""
        if self.kind == RECT:
            return self.w * self.h
        if self.kind == CIRCLE:
            return (314 * self.r * self.r) // 100
        return (self.w * self.h * self.sides) // 4

    def area(self):
        """Apply scale, skew, and distortion with one integer floor."""
        numerator = self.nominal_area() * self.scale
        numerator *= 100 + abs(self.skew)
        numerator *= 100 - self.distort
        return numerator // 1000000

    def status(self):
        """Classify the effective area for threshold policy."""
        value = self.area()
        if value < TINY_LIMIT:
            return "tiny"
        if value > LARGE_LIMIT:
            return "large"
        return "normal"


def valid_ident(value):
    """Check the registry's portable ASCII identity alphabet."""
    if len(value) < 1 or len(value) > 16:
        return False
    for char in value:
        if not (char.isascii() and (char.isalnum() or char == "_")):
            return False
    return True


def build_shape(args):
    """Validate a REGISTER payload and construct a fresh shape."""
    if "id" not in args or "type" not in args:
        return None, "ARG"
    ident = args["id"]
    kind = args["type"]
    if not valid_ident(ident):
        return None, "ARG"
    if kind not in TYPES:
        return None, "TYPE"
    allowed = {"id", "type", "x", "y"}
    if kind == CIRCLE:
        allowed.add("r")
    else:
        allowed.update(("w", "h"))
        if kind == POLYGON:
            allowed.add("sides")
    for key in args:
        if key not in allowed:
            return None, "ARG"
    x = parse_int(args.get("x", "0"), -10000, 10000)
    y = parse_int(args.get("y", "0"), -10000, 10000)
    if x is None or y is None:
        return None, "ARG"
    if kind == CIRCLE:
        r = parse_int(args.get("r"), 1, 10000)
        if r is None:
            return None, "ARG"
        return Shape(ident, kind, x, y, 0, 0, r, 0), None
    w = parse_int(args.get("w"), 1, 10000)
    h = parse_int(args.get("h"), 1, 10000)
    if w is None or h is None:
        return None, "ARG"
    sides = 4 if kind == RECT else parse_int(args.get("sides", "5"), 3, 12)
    if sides is None:
        return None, "ARG"
    return Shape(ident, kind, x, y, w, h, 0, sides), None
