"""Collage entities, symbolic style vocabulary, and frame invariants."""

from lexer import ParseError, parse_ident, parse_int, parse_pair, require_exact

EFFECTS = ("none", "mono", "warm", "cool", "vignette")
MAX_SIDE = 10000
MAX_SLOTS = 64
MAX_BORDER = 32


class Template:
    """A layout canvas with a fixed number of bingo-style slots."""

    def __init__(self, template_id, name, canvas_w, canvas_h, capacity):
        self.id = template_id
        self.name = name
        self.canvas_w = canvas_w
        self.canvas_h = canvas_h
        self.capacity = capacity

    def canvas_area(self):
        return self.canvas_w * self.canvas_h

    def clone(self):
        return Template(self.id, self.name, self.canvas_w,
                        self.canvas_h, self.capacity)


class Photo:
    """One placed photo layer with an integer frame and symbolic style."""

    def __init__(self, photo_id, template_id, slot, x, y, w, h):
        self.id = photo_id
        self.template_id = template_id
        self.slot = slot
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.border = 0
        self.effect = "none"

    def area(self):
        return self.w * self.h

    def clone(self):
        copy = Photo(self.id, self.template_id, self.slot,
                     self.x, self.y, self.w, self.h)
        copy.border = self.border
        copy.effect = self.effect
        return copy


def check_frame(x, y, w, h, canvas_w, canvas_h):
    """Validate a non-negative rectangle fully contained by the canvas."""
    if x < 0 or y < 0 or w < 1 or h < 1:
        raise ParseError("BAD_ARG")
    if x + w > canvas_w or y + h > canvas_h:
        raise ParseError("BAD_ARG")


def create_template(fields):
    """Build a template from an exact CREATE field map."""
    require_exact(fields, ("id", "name", "canvas"), ("capacity",))
    template_id = parse_ident(fields["id"])
    name = parse_ident(fields["name"])
    canvas_w, canvas_h = parse_pair(fields["canvas"], 1, MAX_SIDE)
    capacity = parse_int(fields.get("capacity", "4"), 1, MAX_SLOTS)
    return Template(template_id, name, canvas_w, canvas_h, capacity)


def build_photo(fields, template):
    """Build and bound-check a new layer against its target template."""
    require_exact(fields, ("id", "template", "slot", "x", "y", "w", "h"))
    photo_id = parse_ident(fields["id"])
    if fields["template"] != template.id:
        raise ParseError("BAD_ARG")
    slot = parse_int(fields["slot"], 1, template.capacity)
    x = parse_int(fields["x"], 0, MAX_SIDE)
    y = parse_int(fields["y"], 0, MAX_SIDE)
    w = parse_int(fields["w"], 1, MAX_SIDE)
    h = parse_int(fields["h"], 1, MAX_SIDE)
    check_frame(x, y, w, h, template.canvas_w, template.canvas_h)
    return Photo(photo_id, template.id, slot, x, y, w, h)


def apply_adjustment(photo, fields):
    """Mutate a layer frame only after validating the resulting rectangle."""
    require_exact(fields, ("id",), ("x", "y", "w", "h"))
    if not any(key in fields for key in ("x", "y", "w", "h")):
        raise ParseError("BAD_ARG")
    x = parse_int(fields.get("x", str(photo.x)), 0, MAX_SIDE)
    y = parse_int(fields.get("y", str(photo.y)), 0, MAX_SIDE)
    w = parse_int(fields.get("w", str(photo.w)), 1, MAX_SIDE)
    h = parse_int(fields.get("h", str(photo.h)), 1, MAX_SIDE)
    photo.x, photo.y, photo.w, photo.h = x, y, w, h
    return photo


def apply_style(photo, fields):
    """Apply border and effect values from an exact STYLE field map."""
    require_exact(fields, ("id", "border", "effect"))
    border = parse_int(fields["border"], 0, MAX_BORDER)
    effect = fields["effect"].lower()
    if effect not in EFFECTS:
        raise ParseError("BAD_ARG")
    photo.border = border
    photo.effect = effect
    return photo


def frame_text(photo):
    """Canonical comma-separated frame text used by all renderers."""
    return f"{photo.x},{photo.y},{photo.w},{photo.h}"
