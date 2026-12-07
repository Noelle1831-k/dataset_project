"""Domain entities, invariants and canonical presentation for offers."""
from __future__ import annotations

from dataclasses import dataclass, replace

import lexer

OFFER_ID_MAX = 24
PRODUCT_ID_MAX = 24
RETAILER_MAX = 16
PRICE_MIN, PRICE_MAX = 1, 100000000
SHIP_MIN, SHIP_MAX = 0, 1000000
STOCK_MIN, STOCK_MAX = 0, 1000000
RATING_MIN, RATING_MAX = 0, 10000

OK = "OK"
BAD_ARG = "ERR ARG"
BAD_SYNTAX = "ERR SYNTAX"
DUP = "ERR DUP"
NOT_FOUND = "ERR NOT_FOUND"
EMPTY = "ERR EMPTY"
HISTORY = "ERR HISTORY"
UNKNOWN = "ERR UNKNOWN"


class DomainError(Exception):
    """A recoverable command error carrying a stable wire code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


@dataclass
class Offer:
    """A retailer listing and its mutable price/availability state."""

    offer_id: str
    product_id: str
    retailer: str
    price: int
    shipping: int
    stock: int
    rating: int
    rev: int = 1

    @property
    def landed(self) -> int:
        """Delivered cost in integer cents."""
        return self.price + self.shipping

    @property
    def score(self) -> int:
        """Higher-is-better value score using truncating integer division."""
        return (self.rating * 1000000) // self.landed

    def clone(self) -> "Offer":
        """Return an independent copy suitable for journal snapshots."""
        return replace(self)


def parse_bounded(raw: str, low: int, high: int) -> int:
    """Decode an integer and enforce an inclusive range."""
    value = lexer.parse_int(raw)
    if value is None or value < low or value > high:
        raise DomainError(BAD_ARG)
    return value


def build_offer(tokens: list[str]) -> Offer:
    """Build and validate an offer from seven positional REGISTER fields."""
    offer_id, product_id, retailer = tokens[0], tokens[1], tokens[2]
    if not lexer.valid_ident(offer_id, OFFER_ID_MAX):
        raise DomainError(BAD_ARG)
    if not lexer.valid_ident(product_id, PRODUCT_ID_MAX):
        raise DomainError(BAD_ARG)
    if not lexer.valid_ident(retailer, RETAILER_MAX):
        raise DomainError(BAD_ARG)
    return Offer(
        offer_id=offer_id,
        product_id=product_id,
        retailer=retailer,
        price=parse_bounded(tokens[3], PRICE_MIN, PRICE_MAX),
        shipping=parse_bounded(tokens[4], SHIP_MIN, SHIP_MAX),
        stock=parse_bounded(tokens[5], STOCK_MIN, STOCK_MAX),
        rating=parse_bounded(tokens[6], RATING_MIN, RATING_MAX),
    )


def format_offer(offer: Offer) -> str:
    """Render the stable canonical row used by FILTER."""
    return (
        f"OFFER id={offer.offer_id} product={offer.product_id} "
        f"retailer={offer.retailer} landed={offer.landed} score={offer.score} "
        f"rating={offer.rating} stock={offer.stock} rev={offer.rev}"
    )
