"""Immutable QuickLearn entities, invariants, scoring, and rendering."""

from dataclasses import dataclass, replace
from lexer import LexError, parse_int, parse_name, require

FORMAT_BONUS = {"summary": 250, "guide": 100, "flashcards": 150}
MUTABLE = ("title", "category", "level", "minutes", "rating", "format")


@dataclass(frozen=True)
class Entry:
    """A catalogue summary with validated, immutable domain fields."""

    id: str
    title: str
    category: str
    level: int
    minutes: int
    rating: int
    format: str


def parse_format(fields, required=False):
    """Decode and validate the summary delivery format."""
    if "format" not in fields:
        if required:
            raise LexError("ARG")
        return None
    value = fields["format"]
    if value not in FORMAT_BONUS:
        raise LexError("ARG")
    return value


def build_entry(fields):
    """Construct a registerable entity from decoded command fields."""
    return Entry(
        id=parse_name(fields, "id", 24, True),
        title=parse_name(fields, "title", 40, True),
        category=parse_name(fields, "category", 20, True),
        level=parse_int(fields, "level", 1, 5, required=True),
        minutes=parse_int(fields, "minutes", 1, 600, required=True),
        rating=parse_int(fields, "rating", 0, 10000, required=True),
        format=parse_format(fields, True),
    )


def merged_entry(entry, fields):
    """Apply an update patch while preserving identity and invariants."""
    if not any(key in fields for key in MUTABLE):
        raise LexError("ARG")
    title = parse_name(fields, "title", 40) if "title" in fields else entry.title
    category = parse_name(fields, "category", 20) if "category" in fields else entry.category
    level = parse_int(fields, "level", 1, 5, entry.level)
    minutes = parse_int(fields, "minutes", 1, 600, entry.minutes)
    rating = parse_int(fields, "rating", 0, 10000, entry.rating)
    fmt = parse_format(fields) if "format" in fields else entry.format
    return replace(entry, title=title, category=category, level=level,
                   minutes=minutes, rating=rating, format=fmt)


def quick_score(entry):
    """Compute the exact non-negative integer study score."""
    raw = (entry.rating * 3 + entry.level * 1000
           + (600 - entry.minutes) * 10 + FORMAT_BONUS[entry.format])
    return raw // 2


def rank_key(entry):
    """Produce the canonical multi-key ascending sort key."""
    return (-quick_score(entry), -entry.rating, entry.minutes, -entry.level, entry.id)


def render_item(entry):
    """Render one catalogue row in canonical field order."""
    return ("ITEM id=%s score=%d title=%s category=%s level=%d minutes=%d rating=%d format=%s"
            % (entry.id, quick_score(entry), entry.title, entry.category,
               entry.level, entry.minutes, entry.rating, entry.format))
