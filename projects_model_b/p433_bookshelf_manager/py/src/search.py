"""Filtering, stable multi-key sorting, and top-K leaderboards."""

from domain import ORDERS, SORTS, MAX_SHELF
from lexer import parse_int, valid_word


def filter_books(books, fields):
    """Validate FILTER options and return matching canonical book rows."""
    allowed = {"shelf", "rating_min", "year_min", "year_max", "sort", "order", "limit"}
    extras = set(fields.keys()) - allowed
    if extras:
        return None, "ERR ARG"
    shelf = fields.get("shelf")
    if shelf is not None:
        error = valid_word(shelf, MAX_SHELF, "shelf")
        if error:
            return None, error
    rating_min, error = parse_int(fields.get("rating_min", "0"), 0, 5, "rating")
    if error:
        return None, error
    year_min, error = parse_int(fields.get("year_min", "1000"), 1000, 2100, "year")
    if error:
        return None, error
    year_max, error = parse_int(fields.get("year_max", "2100"), 1000, 2100, "year")
    if error:
        return None, error
    if year_min > year_max:
        return None, "ERR RANGE"
    sort_key = fields.get("sort", "id")
    if sort_key not in SORTS:
        return None, "ERR ARG"
    order = fields.get("order", "asc")
    if order not in ORDERS:
        return None, "ERR ARG"
    limit, error = parse_int(fields.get("limit", "100"), 1, 100, "limit")
    if error:
        return None, error

    selected = [book for book in books
                if (shelf is None or book.shelf == shelf)
                and book.rating >= rating_min
                and year_min <= book.year <= year_max]
    selected = sorted(selected, key=lambda book: book.book_id)
    if sort_key == "rating":
        selected = sorted(selected, key=lambda book: book.rating, reverse=order == "desc")
    elif sort_key == "year":
        selected = sorted(selected, key=lambda book: book.year, reverse=order == "desc")
    elif sort_key == "title":
        selected = sorted(selected, key=lambda book: book.title, reverse=order == "desc")
    elif order == "desc":
        selected = sorted(selected, key=lambda book: book.book_id, reverse=True)
    selected = selected[:limit]
    return [format_book(book) for book in selected], None


def format_book(book):
    """Render one canonical BOOK protocol row."""
    return ("BOOK id=%s title=%s author=%s year=%d shelf=%s rating=%d note=%s"
            % (book.book_id, book.title, book.author, book.year,
               book.shelf, book.rating, book.note))


def leaderboard(books, fields):
    """Rank by rating, then year, with identifier ascending as final tie-break."""
    allowed = {"k", "shelf"}
    extras = set(fields.keys()) - allowed
    if extras:
        return None, "ERR ARG"
    k, error = parse_int(fields.get("k", "10"), 1, 50, "k")
    if error:
        return None, error
    shelf = fields.get("shelf")
    if shelf is not None:
        error = valid_word(shelf, MAX_SHELF, "shelf")
        if error:
            return None, error
    pool = [book for book in books if shelf is None or book.shelf == shelf]
    pool = sorted(pool, key=lambda book: book.book_id)
    pool = sorted(pool, key=lambda book: (-book.rating, -book.year))
    rows = []
    for index, book in enumerate(pool[:k], start=1):
        rows.append("RANK %d id=%s rating=%d year=%d shelf=%s title=%s"
                    % (index, book.book_id, book.rating, book.year,
                       book.shelf, book.title))
    return rows, None
