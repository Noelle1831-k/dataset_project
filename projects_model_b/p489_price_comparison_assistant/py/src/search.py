"""Predicate filtering, deterministic sorting and best-offer ranking."""
from __future__ import annotations

from functools import cmp_to_key

import domain
import lexer
import registry

FILTER_KEYS = {"retailer", "max_landed", "min_rating", "in_stock", "sort", "desc"}
SORT_MODES = {"landed", "score", "rating", "stock"}


def _primary(left: domain.Offer, right: domain.Offer, mode: str) -> int:
    """Compare the selected sort key only."""
    a = getattr(left, mode)
    b = getattr(right, mode)
    if a == b:
        return 0
    return 1 if a > b else -1


def compare_offers(left: domain.Offer, right: domain.Offer, mode: str, desc: bool) -> int:
    """Primary direction followed by a fixed, mode-independent tie chain."""
    primary = _primary(left, right, mode)
    if primary:
        return -primary if desc else primary
    if left.score != right.score:
        return -1 if left.score > right.score else 1
    if left.landed != right.landed:
        return -1 if left.landed < right.landed else 1
    if left.rating != right.rating:
        return -1 if left.rating > right.rating else 1
    if left.stock != right.stock:
        return -1 if left.stock > right.stock else 1
    if left.offer_id == right.offer_id:
        return 0
    return -1 if left.offer_id < right.offer_id else 1


def rank_offers(offers: list[domain.Offer], limit: int) -> list[domain.Offer]:
    """Rank value leaders by score, then cost, quality, stock and id."""
    ordered = sorted(offers, key=cmp_to_key(
        lambda a, b: compare_offers(a, b, "score", True)
    ))
    return ordered[:limit]


def filter_offers(repo: registry.Repository, tokens: list[str]) -> list[str]:
    """Apply bounded AND predicates, then emit a header and offer rows."""
    if len(tokens) < 1:
        raise domain.DomainError(domain.BAD_SYNTAX)
    product_id = tokens[0]
    if not lexer.valid_ident(product_id, domain.PRODUCT_ID_MAX):
        raise domain.DomainError(domain.BAD_ARG)
    retailer: str | None = None
    max_landed: int | None = None
    min_rating: int | None = None
    in_stock: int | None = None
    sort_mode, desc = "landed", False
    seen: set[str] = set()
    for token in tokens[1:]:
        pair = lexer.split_pair(token)
        if pair is None:
            raise domain.DomainError(domain.BAD_SYNTAX)
        key, raw = pair
        if key not in FILTER_KEYS or key in seen:
            raise domain.DomainError(domain.BAD_ARG)
        seen.add(key)
        if key == "retailer":
            if not lexer.valid_ident(raw, domain.RETAILER_MAX):
                raise domain.DomainError(domain.BAD_ARG)
            retailer = raw
        elif key == "max_landed":
            max_landed = domain.parse_bounded(raw, 0, 110000000)
        elif key == "min_rating":
            min_rating = domain.parse_bounded(raw, 0, domain.RATING_MAX)
        elif key == "in_stock":
            in_stock = domain.parse_bounded(raw, 0, 1)
        elif key == "sort":
            if raw not in SORT_MODES:
                raise domain.DomainError(domain.BAD_ARG)
            sort_mode = raw
        else:
            desc = domain.parse_bounded(raw, 0, 1) == 1
    matches = []
    for offer in repo.for_product(product_id):
        if retailer is not None and offer.retailer != retailer:
            continue
        if max_landed is not None and offer.landed > max_landed:
            continue
        if min_rating is not None and offer.rating < min_rating:
            continue
        if in_stock is not None and (offer.stock > 0) != bool(in_stock):
            continue
        matches.append(offer)
    if not matches:
        raise domain.DomainError(domain.EMPTY)
    matches.sort(key=cmp_to_key(lambda a, b: compare_offers(a, b, sort_mode, desc)))
    lines = [f"FILTER product={product_id} matched={len(matches)}"]
    lines.extend(domain.format_offer(offer) for offer in matches)
    return lines


def compare_product(repo: registry.Repository, tokens: list[str]) -> list[str]:
    """Rank the top offers for one product and report visible savings."""
    if len(tokens) < 1:
        raise domain.DomainError(domain.BAD_SYNTAX)
    product_id = tokens[0]
    if not lexer.valid_ident(product_id, domain.PRODUCT_ID_MAX):
        raise domain.DomainError(domain.BAD_ARG)
    limit = 5
    seen = False
    for token in tokens[1:]:
        pair = lexer.split_pair(token)
        if pair is None:
            raise domain.DomainError(domain.BAD_SYNTAX)
        key, raw = pair
        if key != "limit" or seen:
            raise domain.DomainError(domain.BAD_ARG)
        seen = True
        limit = domain.parse_bounded(raw, 1, 50)
    offers = repo.for_product(product_id)
    if not offers:
        raise domain.DomainError(domain.EMPTY)
    ranked = rank_offers(offers, limit)
    best = ranked[0]
    worst_landed = max(offer.landed for offer in offers)
    lines = [
        f"COMPARE product={product_id} matched={len(offers)} ranked={len(ranked)} "
        f"best={best.offer_id} best_landed={best.landed} "
        f"best_score={best.score} savings={worst_landed - best.landed}"
    ]
    for pos, offer in enumerate(ranked, start=1):
        lines.append(
            f"RANK pos={pos} offer={offer.offer_id} landed={offer.landed} "
            f"score={offer.score}"
        )
    return lines
