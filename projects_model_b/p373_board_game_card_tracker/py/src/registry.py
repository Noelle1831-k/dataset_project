"""Indexed card repository with lookup and aggregate helpers."""
from __future__ import annotations

from domain import Card
from lexer import LexError


class Repository:
    """Primary store plus folder/tag secondary indexes."""

    def __init__(self) -> None:
        self.cards: dict[str, Card] = {}
        self.folder_index: dict[str, set[str]] = {}
        self.tag_index: dict[str, set[str]] = {}

    def _index(self, card: Card) -> None:
        self.folder_index.setdefault(card.folder, set()).add(card.card_id)
        self.tag_index.setdefault(card.tag, set()).add(card.card_id)

    def _unindex(self, card: Card) -> None:
        self.folder_index.get(card.folder, set()).discard(card.card_id)
        self.tag_index.get(card.tag, set()).discard(card.card_id)

    def add(self, card: Card) -> None:
        """Insert a uniquely identified card."""
        if card.card_id in self.cards:
            raise LexError("DUP")
        self.cards[card.card_id] = card
        self._index(card)

    def require(self, card_id: str) -> Card:
        """Fetch a card or raise the stable NOTFOUND code."""
        card = self.cards.get(card_id)
        if card is None:
            raise LexError("NOTFOUND")
        return card

    def replace(self, card: Card) -> None:
        """Replace an existing record and repair its secondary indexes."""
        old = self.require(card.card_id)
        self._unindex(old)
        self.cards[card.card_id] = card
        self._index(card)

    def remove(self, card_id: str) -> Card:
        """Delete a record and return it for journal replay."""
        card = self.require(card_id)
        self._unindex(card)
        del self.cards[card_id]
        return card

    def all_cards(self) -> list[Card]:
        """Return records ordered by identifier for deterministic scans."""
        return [self.cards[key] for key in sorted(self.cards)]

    def condition_counts(self) -> dict[str, int]:
        """Count records in each condition bucket."""
        counts: dict[str, int] = {}
        for card in self.cards.values():
            counts[card.condition] = counts.get(card.condition, 0) + 1
        return counts

    def totals(self) -> tuple[int, int, int, int]:
        """Return card, unit, value, and score aggregates."""
        cards = len(self.cards)
        units = sum(card.qty for card in self.cards.values())
        value = sum(card.qty * card.value for card in self.cards.values())
        score = sum(card.score() for card in self.cards.values())
        return cards, units, value, score
