"""Domain entities, closed vocabularies and canvas invariants."""

from lexer import LexError, decode_enum, decode_id, decode_note, decode_int

KINDS = ("rect", "ellipse", "text", "icon", "image")
STYLES = ("solid", "outline", "dashed")
LABELS = ("flow", "ref", "group")
CANVAS_W = 1000
CANVAS_H = 1000
MIN_SCALE_BP = 100
MAX_SCALE_BP = 40000


class Element:
    """A single positioned design element on the fixed canvas."""

    __slots__ = ("eid", "kind", "x", "y", "w", "h", "style", "note")

    def __init__(self, eid, kind, x, y, w, h, style, note=""):
        self.eid = eid
        self.kind = kind
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.style = style
        self.note = note

    def area(self):
        return self.w * self.h

    def clone(self):
        return Element(self.eid, self.kind, self.x, self.y,
                       self.w, self.h, self.style, self.note)


def fits_canvas(x, y, w, h):
    """Invariant: the box lies fully inside the 1000x1000 canvas."""
    if x < 0 or y < 0 or w < 1 or h < 1:
        return False
    if x > CANVAS_W or y > CANVAS_H or w > CANVAS_W or h > CANVAS_H:
        return False
    return x + w <= CANVAS_W and y + h <= CANVAS_H


def clamp(value, lo, hi):
    """Clamp an integer while keeping bounds ordered."""
    if value < lo:
        return lo
    if value > hi:
        return hi
    return value


def make_element(eid, kind, x, y, w, h, style, note):
    """Build a validated element or raise BAD_ARG."""
    decode_id(eid)
    decode_enum(kind, KINDS)
    decode_enum(style, STYLES)
    if not fits_canvas(x, y, w, h):
        raise LexError("BAD_ARG")
    if note:
        decode_note(note)
    return Element(eid, kind, x, y, w, h, style, note)


def move_element(el, dx, dy):
    """Translate an element and clamp it back inside the canvas."""
    el.x = clamp(el.x + dx, 0, CANVAS_W - el.w)
    el.y = clamp(el.y + dy, 0, CANVAS_H - el.h)
    return el


def rescale_element(el, scale_bp):
    """Resize with basis-point floor division, clamped to the canvas edge."""
    if scale_bp < MIN_SCALE_BP or scale_bp > MAX_SCALE_BP:
        raise LexError("BAD_ARG")
    next_w = (el.w * scale_bp) // 10000
    next_h = (el.h * scale_bp) // 10000
    el.w = clamp(next_w, 1, CANVAS_W - el.x)
    el.h = clamp(next_h, 1, CANVAS_H - el.y)
    return el


def element_fields(el):
    """Canonical `key=value` fragment shared by every renderer."""
    return "id=%s kind=%s x=%d y=%d w=%d h=%d style=%s" % (
        el.eid, el.kind, el.x, el.y, el.w, el.h, el.style)
