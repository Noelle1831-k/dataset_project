"""Stateful mutation operations and policy checks."""

from domain import MAX_SAMPLES, VALUE_HIGH, VALUE_LOW, build_series
from journal import JournalLog
from registry import Repository


class OpsError(Exception):
    """A recoverable domain-policy violation."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code


class OperationEngine:
    """Owns all mutations so that every change has a rollback frame."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, ident, name, group):
        """Register an empty series after duplicate and shape checks."""
        if self.repository.contains(ident):
            raise OpsError("DUP_ID", "id already registered")
        series = build_series(ident, name, group)
        self.journal.record(self.repository.snapshot())
        self.repository.add(series)
        return "OK REGISTER id=%s n=0 rev=%d" % (ident, self.repository.revision)

    def append(self, ident, value):
        """Append one bounded sample and report the new vector sum."""
        series = self.repository.get(ident)
        if series is None:
            raise OpsError("NOT_FOUND", "unknown series")
        if len(series.samples) >= MAX_SAMPLES:
            raise OpsError("LIMIT", "sample capacity reached")
        self.journal.record(self.repository.snapshot())
        series.append(value)
        self.repository.commit()
        return "OK APPEND id=%s n=%d sum=%d" % (
            ident, len(series.samples), sum(series.samples))

    def update(self, ident, index, value):
        """Replace one sample without changing vector length."""
        series = self.repository.get(ident)
        if series is None:
            raise OpsError("NOT_FOUND", "unknown series")
        if index < 0 or index >= len(series.samples):
            raise OpsError("INDEX", "sample index outside vector")
        self.journal.record(self.repository.snapshot())
        series.replace(index, value)
        self.repository.commit()
        return "OK UPDATE id=%s index=%d value=%d n=%d" % (
            ident, index, value, len(series.samples))

    def remove(self, ident):
        """Delete a registered series."""
        if not self.repository.contains(ident):
            raise OpsError("NOT_FOUND", "unknown series")
        self.journal.record(self.repository.snapshot())
        self.repository.remove(ident)
        return "OK REMOVE id=%s rev=%d" % (ident, self.repository.revision)

    def rollback(self, requested):
        """Replay up to the requested number of recent mutations."""
        if self.journal.depth() == 0:
            raise OpsError("NO_HISTORY", "nothing to undo")
        applied = self.journal.undo(self.repository, requested)
        return "OK ROLLBACK steps=%d applied=%d rev=%d" % (
            requested, applied, self.repository.revision)


def validate_sample(value):
    """Check an integer sample against the public bounds."""
    if value < VALUE_LOW or value > VALUE_HIGH:
        raise OpsError("VALUE", "sample outside bounds")
    return value


def policy_label(series):
    """Return a compact policy label for registered entities."""
    return "%s/%s" % (series.group, series.ident)
