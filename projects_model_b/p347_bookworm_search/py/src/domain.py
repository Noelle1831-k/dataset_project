"""Book entities, status vocabulary and record invariants."""
from dataclasses import dataclass, replace

from lexer import LexError, keyword_list, parse_int, valid_id

STATUSES = ("available", "borrowed", "wishlist", "lost")
DEFAULT_STATUS = "available"
RATING_MIN, RATING_MAX = 0, 1000
YEAR_MIN, YEAR_MAX = 1000, 2100
PAGES_MIN, PAGES_MAX = 1, 100000
TEXT_LIMIT = 120
GENRE_LIMIT = 40


@dataclass(frozen=True)
class Book:
    """One immutable library record."""

    bid: str
    title: str
    author: str
    year: int
    genre: str
    keywords: tuple
    rating: int
    pages: int
    status: str = DEFAULT_STATUS

    def render(self):
        """Serialize the record back into canonical pipe form."""
        kw = ";".join(self.keywords) if self.keywords else "-"
        return "|".join(
            (self.bid, self.title, self.author, str(self.year), self.genre, kw,
             str(self.rating), str(self.pages), self.status)
        )


def text_field(value, name):
    """Validate a free-text field and return it trimmed."""
    text = value.strip()
    if not text or "|" in text or len(text) > TEXT_LIMIT:
        raise LexError("BAD_ARG", name)
    return text


def genre_field(value):
    """Validate a genre tag, storing it lowercase for stable comparison."""
    text = value.strip().lower()
    if not text or not text.isprintable() or len(text) > GENRE_LIMIT:
        raise LexError("BAD_ARG", "genre")
    return text


def status_field(value):
    """Validate the circulation status vocabulary."""
    text = value.strip().lower()
    if text not in STATUSES:
        raise LexError("BAD_ARG", "status")
    return text


def build_book(fields):
    """Construct a Book from the eight REGISTER pipe fields."""
    if len(fields) != 8:
        raise LexError("SYNTAX", "register arity")
    bid = fields[0].strip()
    if not valid_id(bid):
        raise LexError("BAD_ARG", "id")
    return Book(
        bid=bid,
        title=text_field(fields[1], "title"),
        author=text_field(fields[2], "author"),
        year=parse_int(fields[3], YEAR_MIN, YEAR_MAX, "year"),
        genre=genre_field(fields[4]),
        keywords=keyword_list(fields[5]),
        rating=parse_int(fields[6], RATING_MIN, RATING_MAX, "rating"),
        pages=parse_int(fields[7], PAGES_MIN, PAGES_MAX, "pages"),
    )


def apply_patch(book, patch):
    """Return a new Book with each validated key=value pair applied."""
    changes = {}
    for key, raw in patch.items():
        if key == "title":
            changes["title"] = text_field(raw, "title")
        elif key == "author":
            changes["author"] = text_field(raw, "author")
        elif key == "year":
            changes["year"] = parse_int(raw, YEAR_MIN, YEAR_MAX, "year")
        elif key == "genre":
            changes["genre"] = genre_field(raw)
        elif key == "keywords":
            changes["keywords"] = keyword_list(raw)
        elif key == "rating":
            changes["rating"] = parse_int(raw, RATING_MIN, RATING_MAX, "rating")
        elif key == "pages":
            changes["pages"] = parse_int(raw, PAGES_MIN, PAGES_MAX, "pages")
        elif key == "status":
            changes["status"] = status_field(raw)
    if not changes:
        raise LexError("BAD_ARG", "empty patch")
    return replace(book, **changes)
