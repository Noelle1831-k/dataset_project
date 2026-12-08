"""Stateful clip operations, policy checks, and threshold alerts."""

from domain import build_clip
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Coordinates registry mutations with journal commits."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    @property
    def revision(self):
        return self.journal.revision

    def _commit(self, clip):
        self.registry.put(clip)
        return self.journal.commit(self.registry.snapshot())

    def register(self, ident, source, start_ms, end_ms, priority, score_bp):
        clip, error = build_clip(
            ident, source, start_ms, end_ms, priority, score_bp
        )
        if error is not None:
            return ["ERR " + error]
        if self.registry.has(ident):
            return ["ERR EXISTS"]
        revision = self._commit(clip)
        lines = [
            "OK REGISTER id={} rev={} len={}".format(
                ident, revision, clip.length_ms
            )
        ]
        if clip.is_long:
            lines.append(
                "ALERT LONG_CLIP id={} len={}".format(ident, clip.length_ms)
            )
        return lines

    def update(self, ident, start_ms, end_ms, priority, score_bp):
        existing = self.registry.get(ident)
        built, error = build_clip(
            ident, existing.source if existing else "", start_ms, end_ms,
            priority, score_bp
        )
        if error is not None:
            return ["ERR " + error]
        if existing is None:
            return ["ERR NOT_FOUND"]
        revision = self._commit(built)
        lines = [
            "OK UPDATE id={} rev={} len={}".format(
                ident, revision, built.length_ms
            )
        ]
        if built.is_long:
            lines.append(
                "ALERT LONG_CLIP id={} len={}".format(ident, built.length_ms)
            )
        return lines

    def remove(self, ident):
        if not self.registry.has(ident):
            return ["ERR NOT_FOUND"]
        self.registry.remove(ident)
        revision = self.journal.commit(self.registry.snapshot())
        return ["OK REMOVE id={} rev={}".format(ident, revision)]

    def rollback(self, revision):
        selected = self.journal.rollback(revision)
        if selected is None:
            return ["ERR RANGE"]
        count = self.registry.restore(selected)
        return ["OK ROLLBACK rev={} count={}".format(revision, count)]


def create_engine():
    """Compose the default registry and journal."""
    return OperationEngine(Registry(), JournalLog())
