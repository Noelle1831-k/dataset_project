"""Predicate filtering, total-order sorting and top-K leaderboards."""
from domain import status_field
from lexer import LexError, SORT_KEYS, parse_int, parse_pairs

SEARCH_KEYS = (
    "q", "genre", "year_min", "year_max", "rating_min", "rating_max",
    "pages_min", "pages_max", "status", "sort", "limit",
)


def parse_query(tokens):
    """Decode SEARCH key=value options into a typed predicate dictionary."""
    pairs = parse_pairs(tokens, SEARCH_KEYS)
    query = {}
    if "q" in pairs:
        text = pairs["q"].strip().lower()
        if not text or len(text) > 120:
            raise LexError("BAD_ARG", "q")
        query["q"] = text
    if "genre" in pairs:
        genre = pairs["genre"].strip().lower()
        if not genre:
            raise LexError("BAD_ARG", "genre")
        query["genre"] = genre
    if "status" in pairs:
        query["status"] = status_field(pairs["status"])
    if "sort" in pairs:
        mode = pairs["sort"].strip().lower()
        if mode not in SORT_KEYS:
            raise LexError("BAD_ARG", "sort")
        query["sort"] = mode
    if "limit" in pairs:
        query["limit"] = parse_int(pairs["limit"], 1, 1000, "limit")
    for key, low, high in (
        ("year", 0, 9999), ("rating", 0, 1000), ("pages", 0, 100000),
    ):
        floor_key, ceil_key = key + "_min", key + "_max"
        if floor_key in pairs:
            query[floor_key] = parse_int(pairs[floor_key], low, high, floor_key)
        if ceil_key in pairs:
            query[ceil_key] = parse_int(pairs[ceil_key], low, high, ceil_key)
        if floor_key in query and ceil_key in query:
            if query[floor_key] > query[ceil_key]:
                raise LexError("RANGE", key)
    return query


def matches(book, query):
    """Evaluate every predicate conjunctively against one record."""
    needle = query.get("q")
    if needle is not None:
        haystack = " ".join((book.title, book.author, " ".join(book.keywords))).lower()
        if needle not in haystack:
            return False
    if query.get("genre") is not None and book.genre != query["genre"]:
        return False
    if query.get("status") is not None and book.status != query["status"]:
        return False
    if query.get("year_min") is not None and book.year < query["year_min"]:
        return False
    if query.get("year_max") is not None and book.year > query["year_max"]:
        return False
    if query.get("rating_min") is not None and book.rating < query["rating_min"]:
        return False
    if query.get("rating_max") is not None and book.rating > query["rating_max"]:
        return False
    if query.get("pages_min") is not None and book.pages < query["pages_min"]:
        return False
    if query.get("pages_max") is not None and book.pages > query["pages_max"]:
        return False
    return True


def sort_key(book, mode):
    """Build a fully deterministic composite sort key for one record."""
    title = book.title.lower()
    if mode == "rating_asc":
        return (book.rating, title, book.bid)
    if mode == "year_desc":
        return (-book.year, title, book.bid)
    if mode == "year_asc":
        return (book.year, title, book.bid)
    if mode == "title_asc":
        return (title, book.bid)
    if mode == "pages_asc":
        return (book.pages, title, book.bid)
    return (-book.rating, title, book.bid)


def run_search(repo, tokens):
    """Filter, order and truncate the catalogue; return reply lines."""
    query = parse_query(tokens)
    mode = query.get("sort", "rating_desc")
    hits = [book for book in repo.all_books() if matches(book, query)]
    hits.sort(key=lambda book: sort_key(book, mode))
    limit = query.get("limit", 50)
    rows = hits[:limit]
    lines = ["OK {}".format(len(rows))]
    for book in rows:
        lines.append(book.render())
    return lines


def run_leaderboard(repo, tokens):
    """Rank the highest-rated books, optionally inside one genre."""
    pairs = parse_pairs(tokens, ("k", "genre"))
    if "k" not in pairs:
        raise LexError("BAD_ARG", "k")
    size = parse_int(pairs["k"], 1, 100, "k")
    genre = pairs.get("genre", "").strip().lower()
    if "genre" in pairs and not genre:
        raise LexError("BAD_ARG", "genre")
    pool = [book for book in repo.all_books() if not genre or book.genre == genre]
    if not pool:
        raise LexError("EMPTY", "leaderboard")
    pool.sort(key=lambda book: sort_key(book, "rating_desc"))
    rows = pool[:size]
    lines = ["OK {}".format(len(rows))]
    for rank, book in enumerate(rows, start=1):
        lines.append("{}|{}|{}|{}".format(rank, book.bid, book.rating, book.title))
    return lines
