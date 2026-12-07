"""Predicate filtering, multi-key ordering, and top-K selection."""
from dataclasses import dataclass, field

from domain import MAX_BORDER, MAX_SIDE, ROTATIONS, EngineError
from lexer import decode_uint

SORT_KEYS = ("id", "area", "x", "y")
_VALUE_KEYS = ("min_w", "max_w", "rot", "border_min", "border_max", "limit")


@dataclass
class FilterSpec:
    """Normalized optional filter constraints."""

    min_w: object = None
    max_w: object = None
    rot: object = None
    border_min: object = None
    border_max: object = None
    sort: str = "id"
    limit: int = 0
    seen: dict = field(default_factory=dict)


def parse_filter(tokens):
    """Decode FILTER key=value options with duplicate detection."""
    spec = FilterSpec()
    for token in tokens:
        parts = token.split("=")
        if len(parts) != 2 or not parts[0]:
            raise EngineError("SYNTAX")
        key, text = parts[0], parts[1]
        if key in spec.seen:
            raise EngineError("ARG")
        spec.seen[key] = True
        if key == "sort":
            if text not in SORT_KEYS:
                raise EngineError("ARG")
            spec.sort = text
        elif key in ("min_w", "max_w"):
            value = decode_uint(text, key, MAX_SIDE)
            setattr(spec, key, value)
        elif key == "rot":
            value = decode_uint(text, key, 270)
            if value not in ROTATIONS:
                raise EngineError("ARG")
            spec.rot = value
        elif key in ("border_min", "border_max"):
            value = decode_uint(text, key, MAX_BORDER)
            setattr(spec, key, value)
        elif key == "limit":
            spec.limit = decode_uint(text, key, 1000000)
        else:
            raise EngineError("ARG")
    if spec.min_w is not None and spec.max_w is not None and spec.min_w > spec.max_w:
        raise EngineError("ARG")
    if spec.border_min is not None and spec.border_max is not None and spec.border_min > spec.border_max:
        raise EngineError("ARG")
    return spec


def matches(placement, spec):
    """Evaluate every active predicate with short-circuit guards."""
    if spec.min_w is not None and placement.w < spec.min_w:
        return False
    if spec.max_w is not None and placement.w > spec.max_w:
        return False
    if spec.rot is not None and placement.rotation != spec.rot:
        return False
    if spec.border_min is not None and placement.border < spec.border_min:
        return False
    if spec.border_max is not None and placement.border > spec.border_max:
        return False
    return True


def order_key(placement, sort_name):
    """Return a total-order tuple including deterministic tie-breakers."""
    if sort_name == "area":
        return (-placement.area(), placement.x, placement.y, placement.image_id)
    if sort_name == "x":
        return (placement.x, placement.y, placement.image_id)
    if sort_name == "y":
        return (placement.y, placement.x, placement.image_id)
    return (placement.image_id,)


def select_placements(canvas, spec):
    """Filter, order, and optionally truncate canvas placements."""
    chosen = []
    for image_id in sorted(canvas.placements):
        placement = canvas.placements[image_id]
        if matches(placement, spec):
            chosen.append(placement)
    chosen.sort(key=lambda item: order_key(item, spec.sort))
    if spec.limit > 0:
        chosen = chosen[:spec.limit]
    return chosen
