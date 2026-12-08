"""Domain entities, style constants and invariant checks for filter records."""

from lexer import STYLES, decode_int, decode_style, decode_tags, decode_text, LexError

DEFAULT_CATEGORY = "-"
MAX_RATING = 100
MAX_USES = 1000000


class Filter:
    """A single photo filter record with mutable organizational metadata."""

    def __init__(self, fid, name, category, style, rating, tags, uses=0):
        self.fid = fid
        self.name = name
        self.category = category
        self.style = style
        self.rating = rating
        self.tags = list(tags)
        self.uses = uses

    def tag_text(self):
        """Render tags as a canonical comma joined string, or '-' when empty."""
        if not self.tags:
            return "-"
        return ",".join(self.tags)

    def category_text(self):
        """Render category, falling back to '-' when uncategorized."""
        return self.category if self.category else DEFAULT_CATEGORY

    def to_row(self):
        """Render the canonical FILTER row for this record."""
        return "%s %s %d %d %s %s" % (
            self.fid,
            self.style,
            self.rating,
            self.uses,
            self.category_text(),
            self.tag_text(),
        )


def check_id(raw):
    """Validate an identifier token: alphanumeric plus '_' and '-', bounded."""
    if not raw or len(raw) > 64:
        raise LexError("BAD_SYNTAX")
    for ch in raw:
        if not (ch.isalnum() or ch in "_-"):
            raise LexError("BAD_SYNTAX")
    return raw


def check_name(raw):
    """Validate a display name, mapping '-' to the empty marker."""
    return decode_text(raw, allow_dash=True)


def check_category(raw):
    """Validate a category token, mapping '-' to the uncategorized marker."""
    return decode_text(raw, allow_dash=True)


def check_style(raw):
    """Validate a style token against the fixed enum order."""
    return decode_style(raw)


def check_rating(raw):
    """Validate a rating in the inclusive 0..100 band."""
    try:
        return decode_int(raw, 0, MAX_RATING)
    except LexError:
        raise LexError("BAD_RATING")


def check_uses(raw):
    """Validate a non-negative use counter."""
    try:
        return decode_int(raw, 0, MAX_USES)
    except LexError:
        raise LexError("BAD_USES")


def check_tags(raw):
    """Validate a comma separated tag list."""
    return decode_tags(raw)


def build_filter(fields):
    """Construct a Filter from decoded REGISTER fields, enforcing invariants."""
    fid = check_id(fields.get("id", ""))
    name = check_name(fields.get("name", ""))
    category = check_category(fields.get("category", DEFAULT_CATEGORY))
    style = check_style(fields.get("style", ""))
    rating = check_rating(fields.get("rating", ""))
    tags = check_tags(fields.get("tags", "-"))
    if "uses" in fields:
        uses = check_uses(fields["uses"])
    else:
        uses = 0
    return Filter(fid, name, category, style, rating, tags, uses)


def clone_filter(record):
    """Copy a filter record so callers never mutate shared live state."""
    if record is None:
        return None
    return Filter(
        record.fid,
        record.name,
        record.category,
        record.style,
        record.rating,
        list(record.tags),
        record.uses,
    )


def style_order(style):
    """Return the fixed enum position of a style for deterministic sorting."""
    if style not in STYLES:
        return len(STYLES)
    return STYLES.index(style)
