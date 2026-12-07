"""Layout element entities and integer geometric invariants."""

from dataclasses import dataclass, replace

from lexer import LexError, check_keys, parse_id, parse_int, parse_kind

CANVAS_W = 1000
CANVAS_H = 1000
KINDS = ("box", "text", "image")
MAX_LAYER = 99


@dataclass(frozen=True)
class Element:
    """One layered rectangular object on the layout canvas."""

    eid: str
    kind: str
    x: int
    y: int
    w: int
    h: int
    layer: int

    @property
    def area(self):
        return self.w * self.h

    @property
    def right(self):
        return self.x + self.w

    @property
    def bottom(self):
        return self.y + self.h

    def row(self):
        return (
            f"ROW id={self.eid} kind={self.kind} x={self.x} y={self.y} "
            f"w={self.w} h={self.h} layer={self.layer} area={self.area}"
        )


def checked_int(fields, key, low, high):
    """Decode a bounded integer field."""
    number = parse_int(fields[key], key)
    if number < low or number > high:
        raise LexError("ARG")
    return number


def build_element(fields):
    """Validate a complete REGISTER payload and create an Element."""
    required = ("id", "kind", "x", "y", "w", "h", "layer")
    check_keys(fields, required)
    eid = parse_id(fields["id"])
    kind = parse_kind(fields["kind"])
    x = checked_int(fields, "x", 0, 9999)
    y = checked_int(fields, "y", 0, 9999)
    w = checked_int(fields, "w", 1, 9999)
    h = checked_int(fields, "h", 1, 9999)
    layer = checked_int(fields, "layer", 0, MAX_LAYER)
    return Element(eid, kind, x, y, w, h, layer)


def update_element(element, fields):
    """Clone an element after validating sparse UPDATE assignments."""
    check_keys(fields, (), ("kind", "x", "y", "w", "h", "layer"))
    if not fields:
        raise LexError("ARG")
    changes = {}
    if "kind" in fields:
        changes["kind"] = parse_kind(fields["kind"])
    if "x" in fields:
        changes["x"] = checked_int(fields, "x", 0, 9999)
    if "y" in fields:
        changes["y"] = checked_int(fields, "y", 0, 9999)
    if "w" in fields:
        changes["w"] = checked_int(fields, "w", 1, 9999)
    if "h" in fields:
        changes["h"] = checked_int(fields, "h", 1, 9999)
    if "layer" in fields:
        changes["layer"] = checked_int(fields, "layer", 0, MAX_LAYER)
    return replace(element, **changes)


def overlap_area(left, right):
    """Return positive intersection area for two rectangles."""
    width = min(left.right, right.right) - max(left.x, right.x)
    height = min(left.bottom, right.bottom) - max(left.y, right.y)
    if width <= 0 or height <= 0:
        return 0
    return width * height
