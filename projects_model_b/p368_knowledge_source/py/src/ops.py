"""Stateful source operations with validation-before-mutation semantics."""

from domain import DomainError, apply_update, make_source, merge_span


class OperationEngine:
    """Coordinates repository mutations and their undo snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, ident, title, category, pages, quality):
        if self.registry.find(ident) is not None:
            raise DomainError("DUPLICATE")
        source = make_source(ident, title, category, pages, quality)
        self.journal.record(self.registry.snapshot())
        self.registry.add(source)
        return self.registry.bump()

    def update(self, ident, field, raw_value, decode_int):
        source = self.registry.find(ident)
        if source is None:
            raise DomainError("NOT_FOUND")
        candidate = source.copy()
        apply_update(candidate, field, raw_value, decode_int)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(candidate)
        return self.registry.bump()

    def remove(self, ident):
        if self.registry.find(ident) is None:
            raise DomainError("NOT_FOUND")
        self.journal.record(self.registry.snapshot())
        self.registry.remove(ident)
        return self.registry.bump()

    def highlight(self, ident, start, end):
        source = self.registry.find(ident)
        if source is None:
            raise DomainError("NOT_FOUND")
        if start < 0 or end > source.pages or start >= end:
            raise DomainError("DOMAIN")
        candidate = source.copy()
        candidate.spans = merge_span(candidate.spans, start, end)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(candidate)
        version = self.registry.bump()
        return candidate, version

    def rollback(self, steps):
        snapshot = self.journal.restore(steps)
        if snapshot is None:
            raise DomainError("ROLLBACK_RANGE")
        self.registry.restore(snapshot)
        return self.registry.version, self.registry.count()
