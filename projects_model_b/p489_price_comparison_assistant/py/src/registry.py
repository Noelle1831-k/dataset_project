"""Indexed repository for offer entities and aggregate lookups."""
from __future__ import annotations

from typing import Iterable

import domain


class Repository:
    """In-memory offer index keyed by offer id."""

    def __init__(self) -> None:
        self._offers: dict[str, domain.Offer] = {}

    def __len__(self) -> int:
        """Number of currently registered offers."""
        return len(self._offers)

    def has(self, offer_id: str) -> bool:
        """Membership check used before duplicate creation."""
        return offer_id in self._offers

    def get(self, offer_id: str) -> domain.Offer | None:
        """Look up one offer without exposing the index."""
        return self._offers.get(offer_id)

    def add(self, offer: domain.Offer) -> None:
        """Insert a new offer; callers enforce uniqueness first."""
        self._offers[offer.offer_id] = offer

    def save(self, offer: domain.Offer) -> None:
        """Replace one offer revision in place by its stable id."""
        self._offers[offer.offer_id] = offer

    def remove(self, offer_id: str) -> None:
        """Delete an offer known to exist."""
        del self._offers[offer_id]

    def all(self) -> list[domain.Offer]:
        """Return offers in canonical id order for stable traversal."""
        return [self._offers[key] for key in sorted(self._offers)]

    def for_product(self, product_id: str) -> list[domain.Offer]:
        """Select the product bucket, then order it by id."""
        return [offer for offer in self.all() if offer.product_id == product_id]

    def snapshot(self) -> dict[str, domain.Offer]:
        """Deep-copy state so later mutations cannot alter history."""
        return {key: offer.clone() for key, offer in self._offers.items()}

    def restore(self, snapshot: dict[str, domain.Offer]) -> None:
        """Replace current state with independent snapshot copies."""
        self._offers = {key: offer.clone() for key, offer in snapshot.items()}

    def counts(self, offers: Iterable[domain.Offer]) -> tuple[int, int]:
        """Count distinct products and retailers in a selected set."""
        products = {offer.product_id for offer in offers}
        retailers = {offer.retailer for offer in offers}
        return len(products), len(retailers)
