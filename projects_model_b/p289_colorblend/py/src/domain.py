"""Color-stop entity invariants and exact integer blend arithmetic."""

from dataclasses import dataclass

from lexer import DIRECTIONS, LexError, parse_color, parse_direction, parse_id


@dataclass(frozen=True)
class Entity:
    """An immutable gradient color stop."""

    ident: str
    color: str
    opacity: int
    position: int
    direction: str


def build_entity(ident, color, opacity, position, direction):
    """Build a validated stop from already typed command fields."""
    ident = parse_id(ident)
    color = parse_color(color)
    direction = parse_direction(direction)
    if opacity < 0 or opacity > 10000 or position < 0 or position > 10000:
        raise LexError("RANGE")
    return Entity(ident, color, opacity, position, direction)


def strength(entity):
    """Compute the basis-point blend strength using non-negative floor math."""
    return (entity.opacity * (entity.position + 10000)) // 20000


def with_changes(entity, changes):
    """Return a new stop after applying validated key/value changes."""
    ident = entity.ident
    color = changes.get("color", entity.color)
    opacity = changes.get("opacity", entity.opacity)
    position = changes.get("position", entity.position)
    direction = changes.get("direction", entity.direction)
    return build_entity(ident, color, opacity, position, direction)


def same_entity(left, right):
    """Check all observable fields for a no-op update."""
    return (left.ident == right.ident and left.color == right.color
            and left.opacity == right.opacity and left.position == right.position
            and left.direction == right.direction)


def direction_rank(direction):
    """Map a direction to a stable ordinal used by summaries."""
    return DIRECTIONS.index(direction)
