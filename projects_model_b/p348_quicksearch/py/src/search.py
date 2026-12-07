"""Predicate filtering, relevance ranking and deterministic sorting."""

from functools import cmp_to_key
from domain import ORDERS, SORTS
from lexer import decode_int, lower_token, valid_text

SEARCH_KEYS = {"query", "limit"}
FILTER_KEYS = {
    "genre", "year_min", "year_max", "min_words", "max_words",
    "min_rating", "sort", "order", "limit",
}


def parse_search(pairs):
    """Validate SEARCH options and materialize a normalized query."""
    if set(pairs) - SEARCH_KEYS or "query" not in pairs:
        return None, "BAD_ARG"
    if not valid_text(pairs["query"], 48):
        return None, "BAD_ARG"
    limit, error = decode_int(pairs.get("limit", "5"), 1, 50)
    if error is not None:
        return None, error
    return {"query": lower_token(pairs["query"]), "limit": limit}, None


def relevance(book, query):
    """Compute an integer search score from matching book fields."""
    title = lower_token(book.title)
    author = lower_token(book.author)
    genre = lower_token(book.genre)
    score = 0
    if query in title:
        score += 1000
    if query in author:
        score += 500
    if query in genre:
        score += 300
    if query == title:
        score += 200
    return score


def search_books(books, query, limit):
    """Return ranked (book, score) pairs with stable tie breaks."""
    hits = []
    for book in books:
        score = relevance(book, query)
        if score > 0:
            hits.append((book, score))
    hits.sort(key=lambda item: (-item[1], -item[0].rating, item[0].id))
    return hits[:limit]


def parse_filter(pairs):
    """Validate filter predicates, sorting options and result bounds."""
    if set(pairs) - FILTER_KEYS:
        return None, "BAD_ARG"
    criteria = {
        "genre": None, "year_min": None, "year_max": None,
        "min_words": None, "max_words": None, "min_rating": None,
        "sort": "rating", "order": "desc", "limit": 20,
    }
    if "genre" in pairs:
        if not valid_text(pairs["genre"], 20):
            return None, "BAD_ARG"
        criteria["genre"] = lower_token(pairs["genre"])
    ranges = {
        "year_min": (0, 9999), "year_max": (0, 9999),
        "min_words": (0, 10000000), "max_words": (0, 10000000),
        "min_rating": (0, 10000),
    }
    for key, bounds in ranges.items():
        if key in pairs:
            value, error = decode_int(pairs[key], *bounds)
            if error is not None:
                return None, error
            criteria[key] = value
    for key in ("sort", "order"):
        if key in pairs:
            if pairs[key] not in (SORTS if key == "sort" else ORDERS):
                return None, "BAD_ARG"
            criteria[key] = pairs[key]
    limit, error = decode_int(pairs.get("limit", "20"), 1, 100)
    if error is not None:
        return None, error
    criteria["limit"] = limit
    if (criteria["year_min"] is not None and criteria["year_max"] is not None
            and criteria["year_min"] > criteria["year_max"]):
        return None, "RANGE"
    if (criteria["min_words"] is not None and criteria["max_words"] is not None
            and criteria["min_words"] > criteria["max_words"]):
        return None, "RANGE"
    return criteria, None


def matches(book, criteria):
    """Evaluate every inclusive predicate against one book."""
    if criteria["genre"] is not None and lower_token(book.genre) != criteria["genre"]:
        return False
    if criteria["year_min"] is not None and book.year < criteria["year_min"]:
        return False
    if criteria["year_max"] is not None and book.year > criteria["year_max"]:
        return False
    if criteria["min_words"] is not None and book.words < criteria["min_words"]:
        return False
    if criteria["max_words"] is not None and book.words > criteria["max_words"]:
        return False
    if criteria["min_rating"] is not None and book.rating < criteria["min_rating"]:
        return False
    return True


def compare_books(left, right, field, order):
    """Compare by selected field, then by ascending id for stable ties."""
    if field == "title":
        left_value = lower_token(left.title)
        right_value = lower_token(right.title)
    else:
        left_value = getattr(left, field)
        right_value = getattr(right, field)
    if left_value != right_value:
        if order == "desc":
            return -1 if left_value > right_value else 1
        return -1 if left_value < right_value else 1
    if left.id == right.id:
        return 0
    return -1 if left.id < right.id else 1


def filter_books(books, criteria):
    """Apply predicates, sort matched books and cap the output."""
    selected = [book for book in books if matches(book, criteria)]
    selected.sort(key=cmp_to_key(
        lambda a, b: compare_books(a, b, criteria["sort"], criteria["order"])))
    return selected[:criteria["limit"]]
