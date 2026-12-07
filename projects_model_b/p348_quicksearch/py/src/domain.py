"""Book entity construction and field-level invariants."""

from lexer import decode_int, valid_text

FIELDS = ("id", "title", "author", "year", "genre", "words", "rating")
MUTABLE_FIELDS = ("title", "author", "year", "genre", "words", "rating")
TEXT_LIMITS = {"title": 48, "author": 32, "genre": 20}
INT_LIMITS = {
    "id": (1, 1000000), "year": (0, 9999), "words": (0, 10000000),
    "rating": (0, 10000),
}
SORTS = ("rating", "year", "words", "title", "id")
ORDERS = ("asc", "desc")


class Book:
    """Immutable-by-convention book value held by the registry."""

    __slots__ = ("id", "title", "author", "year", "genre", "words", "rating")

    def __init__(self, book_id, title, author, year, genre, words, rating):
        self.id = book_id
        self.title = title
        self.author = author
        self.year = year
        self.genre = genre
        self.words = words
        self.rating = rating

    def copy(self):
        """Return an independent copy suitable for journal snapshots."""
        return Book(self.id, self.title, self.author, self.year,
                    self.genre, self.words, self.rating)


def build_book(pairs):
    """Build a complete validated Book, or return a stable error code."""
    if set(pairs) != set(FIELDS):
        return None, "BAD_ARG"
    book = Book(0, "", "", 0, "", 0, 0)
    for field in FIELDS:
        value = pairs[field]
        if field in TEXT_LIMITS:
            if not valid_text(value, TEXT_LIMITS[field]):
                return None, "BAD_ARG"
        else:
            number, error = decode_int(value, *INT_LIMITS[field])
            if error is not None:
                return None, error
            setattr(book, field, number)
        if field in TEXT_LIMITS:
            setattr(book, field, value)
    return book, None


def update_book(book, pairs):
    """Validate update arguments and return a modified copy."""
    if "id" not in pairs or len(pairs) < 2:
        return None, "BAD_ARG"
    for key in pairs:
        if key != "id" and key not in MUTABLE_FIELDS:
            return None, "BAD_ARG"
    result = book.copy()
    for key, value in pairs.items():
        if key == "id":
            continue
        if key in TEXT_LIMITS:
            if not valid_text(value, TEXT_LIMITS[key]):
                return None, "BAD_ARG"
            setattr(result, key, value)
        else:
            number, error = decode_int(value, *INT_LIMITS[key])
            if error is not None:
                return None, error
            setattr(result, key, number)
    return result, None


def parse_choice(value, choices):
    """Validate a lower-case enumerated option."""
    token = value.lower() if value is not None else ""
    return token if token in choices else None
