"""Catalog entities, field bounds and immutable product construction."""
from dataclasses import dataclass
from lexer import LexError, parse_int, parse_word

PRICE_MIN, PRICE_MAX = 1, 100000000
STOCK_MIN, STOCK_MAX = 0, 10000000
RATING_MIN, RATING_MAX = 0, 50000
ID_LIMIT = 16


@dataclass
class Product:
    """One comparable product offer in the local catalog."""
    pid: str
    name: str
    category: str
    price: int
    stock: int
    rating: int


def product_id(text):
    """Validate a primary product identifier."""
    return parse_word(text, ID_LIMIT)


def build_product(args):
    """Construct and validate a product from six positional fields."""
    if len(args) != 6:
        raise LexError("SYNTAX", "REGISTER expects 6 fields")
    return Product(
        product_id(args[0]),
        parse_word(args[1], 24),
        parse_word(args[2], 24),
        parse_int(args[3], PRICE_MIN, PRICE_MAX),
        parse_int(args[4], STOCK_MIN, STOCK_MAX),
        parse_int(args[5], RATING_MIN, RATING_MAX),
    )


def numeric_fields(args):
    """Decode the three replaceable numeric fields for UPDATE."""
    if len(args) != 3:
        raise LexError("SYNTAX", "UPDATE expects id and 3 values")
    return (
        parse_int(args[0], PRICE_MIN, PRICE_MAX),
        parse_int(args[1], STOCK_MIN, STOCK_MAX),
        parse_int(args[2], RATING_MIN, RATING_MAX),
    )
