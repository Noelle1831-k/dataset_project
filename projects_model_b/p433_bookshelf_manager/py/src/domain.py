"""Book entities, field rules, and immutable snapshot construction."""

from dataclasses import dataclass, replace

from lexer import parse_int, valid_word

MIN_YEAR = 1000
MAX_YEAR = 2100
MIN_RATING = 0
MAX_RATING = 5
MAX_ID = 24
MAX_SHELF = 16
MAX_NOTE = 32
MAX_TEXT = 40
SORTS = ("rating", "year", "title", "id")
ORDERS = ("asc", "desc")


@dataclass(frozen=True)
class Book:
    """An immutable catalog record; replacement produces rollback snapshots."""
    book_id: str
    title: str
    author: str
    year: int
    shelf: str
    rating: int
    note: str = "-"

    def copy_with(self, **changes):
        """Return a changed copy without mutating the original."""
        return replace(self, **changes)


def _check_string(value, limit, label):
    error = valid_word(value, limit, label)
    if error is not None:
        return None, error
    return value, None


def build_book(fields):
    """Validate a complete REGISTER payload and build a Book."""
    required = {"id", "title", "author", "year", "shelf", "rating"}
    if not required.issubset(fields.keys()):
        return None, "ERR ARG"
    extras = set(fields.keys()) - required - {"note"}
    if extras:
        return None, "ERR ARG"
    book_id, error = _check_string(fields["id"], MAX_ID, "id")
    if error:
        return None, error
    title, error = _check_string(fields["title"], MAX_TEXT, "title")
    if error:
        return None, error
    author, error = _check_string(fields["author"], MAX_TEXT, "author")
    if error:
        return None, error
    year, error = parse_int(fields["year"], MIN_YEAR, MAX_YEAR, "year")
    if error:
        return None, error
    rating, error = parse_int(fields["rating"], MIN_RATING, MAX_RATING, "rating")
    if error:
        return None, error
    shelf, error = _check_string(fields["shelf"], MAX_SHELF, "shelf")
    if error:
        return None, error
    note = fields.get("note", "-")
    note, error = _check_string(note, MAX_NOTE, "note")
    if error:
        return None, error
    return Book(book_id, title, author, year, shelf, rating, note), None


def build_update(book, fields):
    """Validate mutable fields and return a replacement Book."""
    allowed = {"id", "rating", "shelf", "note"}
    extras = set(fields.keys()) - allowed
    if extras:
        return None, "ERR ARG"
    if not ({"rating", "shelf", "note"} & set(fields.keys())):
        return None, "ERR ARG"
    changes = {}
    if "rating" in fields:
        rating, error = parse_int(fields["rating"], MIN_RATING, MAX_RATING, "rating")
        if error:
            return None, error
        changes["rating"] = rating
    if "shelf" in fields:
        shelf, error = _check_string(fields["shelf"], MAX_SHELF, "shelf")
        if error:
            return None, error
        changes["shelf"] = shelf
    if "note" in fields:
        note, error = _check_string(fields["note"], MAX_NOTE, "note")
        if error:
            return None, error
        changes["note"] = note
    return book.copy_with(**changes), None
