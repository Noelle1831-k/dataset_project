"""Stateful offer mutations, validation policy and rollback commands."""
from __future__ import annotations

import domain
import journal
import lexer
import registry

UPDATE_RANGES = {
    "price": (domain.PRICE_MIN, domain.PRICE_MAX),
    "shipping": (domain.SHIP_MIN, domain.SHIP_MAX),
    "stock": (domain.STOCK_MIN, domain.STOCK_MAX),
    "rating": (domain.RATING_MIN, domain.RATING_MAX),
}


class OperationEngine:
    """Executes the write half of the line protocol."""

    def __init__(self, repo: registry.Repository, log: journal.JournalLog) -> None:
        self.repo = repo
        self.log = log

    def register(self, tokens: list[str]) -> str:
        """Create one offer after validating all fields and uniqueness."""
        if len(tokens) != 7:
            raise domain.DomainError(domain.BAD_SYNTAX)
        offer = domain.build_offer(tokens)
        if self.repo.has(offer.offer_id):
            raise domain.DomainError(domain.DUP)
        self.log.capture(self.repo)
        self.repo.add(offer)
        return (
            f"OK REGISTER offer={offer.offer_id} landed={offer.landed} "
            f"score={offer.score} rev={offer.rev}"
        )

    def update(self, tokens: list[str]) -> str:
        """Apply one or more key=value edits and increment the revision."""
        if len(tokens) < 2:
            raise domain.DomainError(domain.BAD_SYNTAX)
        offer_id = tokens[0]
        if not lexer.valid_ident(offer_id, domain.OFFER_ID_MAX):
            raise domain.DomainError(domain.BAD_ARG)
        current = self.repo.get(offer_id)
        if current is None:
            raise domain.DomainError(domain.NOT_FOUND)
        pending = current.clone()
        seen: set[str] = set()
        for token in tokens[1:]:
            pair = lexer.split_pair(token)
            if pair is None:
                raise domain.DomainError(domain.BAD_SYNTAX)
            key, raw = pair
            if key not in UPDATE_RANGES or key in seen:
                raise domain.DomainError(domain.BAD_ARG)
            seen.add(key)
            low, high = UPDATE_RANGES[key]
            setattr(pending, key, domain.parse_bounded(raw, low, high))
        pending.rev += 1
        self.log.capture(self.repo)
        self.repo.save(pending)
        return (
            f"OK UPDATE offer={pending.offer_id} landed={pending.landed} "
            f"score={pending.score} rev={pending.rev}"
        )

    def remove(self, tokens: list[str]) -> str:
        """Delete a known offer and retain its undo snapshot."""
        if len(tokens) != 1:
            raise domain.DomainError(domain.BAD_SYNTAX)
        offer_id = tokens[0]
        if not lexer.valid_ident(offer_id, domain.OFFER_ID_MAX):
            raise domain.DomainError(domain.BAD_ARG)
        if self.repo.get(offer_id) is None:
            raise domain.DomainError(domain.NOT_FOUND)
        self.log.capture(self.repo)
        self.repo.remove(offer_id)
        return f"OK REMOVE offer={offer_id} remaining={len(self.repo)}"

    def rollback(self, tokens: list[str]) -> str:
        """Replay one historical snapshot selected by an undo distance."""
        if len(tokens) != 1:
            raise domain.DomainError(domain.BAD_SYNTAX)
        steps = lexer.parse_int(tokens[0])
        if steps is None:
            raise domain.DomainError(domain.BAD_ARG)
        if steps < 1 or steps > len(self.log):
            raise domain.DomainError(domain.HISTORY)
        remaining = self.log.rollback(self.repo, steps)
        return f"OK ROLLBACK steps={steps} offers={remaining}"
