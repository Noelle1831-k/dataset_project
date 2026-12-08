"""Stateful fare operations and rollback policy."""
from domain import (Quote, registration, update_request, quote_request,
                    steps_request)
from lexer import InputError
from metrics import render_quote_lines, render_rollback


class OperationEngine:
    """Coordinates registry mutations, journal deltas and domain replies."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        """Add a provider unless its identifier is already registered."""
        provider = registration(pairs)
        if self.registry.find_provider(provider.ident) is not None:
            raise InputError("DUPLICATE")
        index = len(self.registry.providers)
        self.journal.record_provider(index)
        self.registry.add_provider(provider)
        return ["OK provider=" + provider.ident + " mode=" + provider.mode]

    def update(self, pairs):
        """Apply a promotion to an existing provider."""
        ident, discount = update_request(pairs)
        provider = self.registry.find_provider(ident)
        if provider is None:
            raise InputError("NOT_FOUND")
        index = self.registry.providers.index(provider)
        self.journal.record_discount(index, provider.discount_bp)
        self.registry.update_discount(ident, discount)
        return ["OK provider=" + ident + " discount_bp=" + str(discount)]

    def quote(self, pairs):
        """Compare every provider and persist one ranked quote batch."""
        route, distance, duration = quote_request(pairs)
        if not self.registry.providers:
            raise InputError("EMPTY")
        ranked = []
        for provider in self.registry.providers:
            ranked.append((provider.fare(distance, duration), provider))
        ranked.sort(key=lambda item: (item[0], item[1].ident))
        self.journal.record_quotes(len(self.registry.quotes))
        batch = []
        for rank, item in enumerate(ranked, 1):
            fare, provider = item
            batch.append(Quote(route, provider.ident, provider.mode, fare, rank == 1))
        self.registry.add_quotes(batch)
        return render_quote_lines(batch, ranked)

    def rollback(self, pairs):
        """Reverse up to the requested number of recent mutations."""
        steps = steps_request(pairs)
        if self.journal.count() == 0:
            raise InputError("EMPTY")
        undone = 0
        while undone < steps:
            entry = self.journal.pop()
            if entry is None:
                break
            if entry["kind"] == "provider":
                self.registry.remove_provider_at(entry["index"])
            elif entry["kind"] == "discount":
                provider = self.registry.providers[entry["index"]]
                provider.discount_bp = entry["old"]
            else:
                self.registry.truncate_quotes(entry["old_count"])
            undone += 1
        return [render_rollback(undone, self.journal.count())]
