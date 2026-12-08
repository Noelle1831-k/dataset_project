"""Layer entities, domain constants, and invariant checks."""
from dataclasses import dataclass, replace

KINDS = ("rect", "ellipse", "path")
UPDATE_FIELDS = ("w", "h", "fill")
MAX_DIMENSION = 4096
MAX_FILL = 10000
MAX_ID = 1000000000


@dataclass
class Shape:
    """A persistent vector layer."""
    id: int
    kind: str
    width: int
    height: int
    fill: int

    @property
    def area(self):
        return self.width * self.height


def clone(shape):
    """Copy a layer without aliasing its scalar state."""
    return replace(shape)


def validate_id(value):
    return value is not None and 1 <= value <= MAX_ID


def validate_kind(kind):
    return kind in KINDS


def validate_field(field):
    return field in UPDATE_FIELDS


def validate_value(field, value):
    if value is None:
        return False
    if field in ("w", "h"):
        return 1 <= value <= MAX_DIMENSION
    return 0 <= value <= MAX_FILL


def build_shape(shape_id, kind, width, height, fill):
    """Build a canonical layer or raise ValueError with an error code."""
    if not validate_id(shape_id) or not validate_kind(kind):
        raise ValueError("ARG")
    if not validate_value("w", width) or not validate_value("h", height):
        raise ValueError("ARG")
    if not validate_value("fill", fill):
        raise ValueError("ARG")
    return Shape(shape_id, kind, width, height, fill)


def shape_line(shape):
    """Render one stable key=value layer record."""
    return ("SHAPE id=%d kind=%s w=%d h=%d fill=%d area=%d" %
            (shape.id, shape.kind, shape.width, shape.height, shape.fill, shape.area))
