"""Predicate filtering, deterministic sorting and top-K rankings."""
from dataclasses import dataclass, field
from domain import PRICE_MAX, RATING_MAX
from lexer import LexError, parse_enum, parse_int, parse_option, parse_word

SEARCH_KEYS = {"category", "min_price", "max_price", "min_rating", "sort", "limit"}
LEADER_KEYS = {"category", "k"}


@dataclass
class SearchQuery:
    """Normalized search criteria with integer defaults."""
    category: str = None
    min_price: int = 0
    max_price: int = PRICE_MAX
    min_rating: int = 0
    sort: str = "id"
    limit: int = 100


def parse_search(args):
    """Decode key=value criteria and reject duplicates/conflicts."""
    query = SearchQuery()
    seen = set()
    for raw in args:
        key, text = parse_option(raw, SEARCH_KEYS)
        if key in seen:
            raise LexError("SYNTAX", "duplicate option")
        seen.add(key)
        if key == "category":
            query.category = parse_word(text, 24)
        elif key == "min_price":
            query.min_price = parse_int(text, 0, PRICE_MAX)
        elif key == "max_price":
            query.max_price = parse_int(text, 0, PRICE_MAX)
        elif key == "min_rating":
            query.min_rating = parse_int(text, 0, RATING_MAX)
        elif key == "sort":
            query.sort = parse_enum(text, {"price", "rating", "name", "id"})
        else:
            query.limit = parse_int(text, 1, 100)
    if query.min_price > query.max_price:
        raise LexError("ARG", "inverted price range")
    return query


def _matches(item, query):
    return (
        (query.category is None or item.category == query.category)
        and item.price >= query.min_price
        and item.price <= query.max_price
        and item.rating >= query.min_rating
    )


def _order_key(item, sort):
    if sort == "price":
        return (item.price, -item.rating, item.name, item.pid)
    if sort == "rating":
        return (-item.rating, item.price, item.name, item.pid)
    if sort == "name":
        return (item.name, item.pid)
    return (item.pid,)


def render_item(item, numbered=False, rank=0):
    """Canonical one-line item or leaderboard row."""
    if numbered:
        return "RANK=%d id=%s rating=%d price=%d" % (
            rank, item.pid, item.rating, item.price
        )
    return "ITEM id=%s name=%s category=%s price=%d stock=%d rating=%d" % (
        item.pid, item.name, item.category, item.price, item.stock, item.rating
    )


def run_search(registry, args):
    """Filter, order and cap a catalog scan, returning display lines."""
    query = parse_search(args)
    hits = [item for item in registry.all() if _matches(item, query)]
    hits.sort(key=lambda item: _order_key(item, query.sort))
    hits = hits[: query.limit]
    return ["COUNT %d" % len(hits)] + [render_item(item) for item in hits]


def run_leaderboard(registry, args):
    """Rank highest-rated products, breaking ties by price then id."""
    category = None
    k = 5
    seen = set()
    for raw in args:
        key, text = parse_option(raw, LEADER_KEYS)
        if key in seen:
            raise LexError("SYNTAX", "duplicate option")
        seen.add(key)
        if key == "category":
            category = parse_word(text, 24)
        else:
            k = parse_int(text, 1, 100)
    hits = [item for item in registry.all() if category is None or item.category == category]
    hits.sort(key=lambda item: (-item.rating, item.price, item.name, item.pid))
    hits = hits[:k]
    lines = ["LEADERBOARD %d" % len(hits)]
    for index, item in enumerate(hits, 1):
        lines.append(render_item(item, True, index))
    return lines
