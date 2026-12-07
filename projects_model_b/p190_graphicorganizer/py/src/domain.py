"""Graphic element entities, grid template, and invariant checks."""
from dataclasses import dataclass, replace

from lexer import CliError, decode_int, decode_word

KINDS = ("shape", "icon", "image", "label")
STYLES = ("flat", "outline", "shadow", "accent")
CANVAS = 10000


@dataclass(frozen=True)
class Element:
    """An immutable placed graphic with an integer bounding rectangle."""

    id: str
    kind: str
    x: int
    y: int
    w: int
    h: int
    layer: int
    style: str
    label: str

    def area(self):
        """Return the non-negative rectangle area."""
        return self.w * self.h

    def as_dict(self):
        """Return a plain record suitable for journal snapshots."""
        return {
            "id": self.id, "kind": self.kind, "x": self.x, "y": self.y,
            "w": self.w, "h": self.h, "layer": self.layer,
            "style": self.style, "label": self.label,
        }

    @classmethod
    def from_dict(cls, record):
        """Rebuild an element from a trusted journal record."""
        return cls(**record)


@dataclass(frozen=True)
class Grid:
    """A deterministic column/row template for placement guidance."""

    cols: int = 8
    rows: int = 6
    cell: int = 100
    gap: int = 0

    def capacity(self):
        """Return the number of template cells."""
        return self.cols * self.rows


def validate_rect(x, y, w, h, layer):
    """Enforce canvas and layer invariants for a rectangle."""
    if x < 0 or y < 0 or w < 1 or h < 1 or layer < 0 or layer > 99:
        raise CliError("ARG")
    if x + w > CANVAS or y + h > CANVAS:
        raise CliError("BOUNDS")


def build_element(fields):
    """Build a validated element from complete ADD fields."""
    entry = Element(
        id=decode_word(fields["id"], "id"),
        kind=_kind(fields["kind"]),
        x=decode_int(fields["x"], 0, CANVAS),
        y=decode_int(fields["y"], 0, CANVAS),
        w=decode_int(fields["w"], 1, CANVAS),
        h=decode_int(fields["h"], 1, CANVAS),
        layer=decode_int(fields["layer"], 0, 99),
        style=_style(fields["style"]),
        label=decode_word(fields.get("label", "none"), "label"),
    )
    validate_rect(entry.x, entry.y, entry.w, entry.h, entry.layer)
    return entry


def update_element(entry, fields):
    """Return a changed immutable copy after validating each supplied field."""
    changes = {}
    for key, value in fields.items():
        if key == "id":
            continue
        if key in ("kind", "style"):
            changes[key] = _kind(value) if key == "kind" else _style(value)
        elif key == "label":
            changes[key] = decode_word(value, "label")
        else:
            changes[key] = decode_int(value, 0, 99 if key == "layer" else CANVAS)
    if not changes:
        raise CliError("ARG")
    candidate = replace(entry, **changes)
    validate_rect(candidate.x, candidate.y, candidate.w, candidate.h, candidate.layer)
    return candidate


def build_grid(fields):
    """Build and validate a grid template from decoded fields."""
    return Grid(
        cols=decode_int(fields["cols"], 1, 100),
        rows=decode_int(fields["rows"], 1, 100),
        cell=decode_int(fields["cell"], 1, 500),
        gap=decode_int(fields["gap"], 0, 100),
    )


def _kind(value):
    word = decode_word(value)
    if word not in KINDS:
        raise CliError("ARG")
    return word


def _style(value):
    word = decode_word(value)
    if word not in STYLES:
        raise CliError("ARG")
    return word
