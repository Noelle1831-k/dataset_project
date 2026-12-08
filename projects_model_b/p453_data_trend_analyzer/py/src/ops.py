"""Journaled mutation policy and trend computation routines."""

import domain
import lexer
from registry import Registry, RegistrySnapshot


class OperationEngine:
    """Apply validated mutations while recording replayable history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, ident, label):
        """Create a uniquely identified series."""
        if not lexer.valid_name(ident):
            return "ERR ID"
        if not lexer.valid_label(label):
            return "ERR LABEL"
        if self.registry.get(ident) is not None:
            return "ERR DUP"
        series = domain.make_series(ident, label)
        self.registry.create(series)
        self.journal.record("REGISTER", ident, 0, 0, label)
        return "OK REGISTER id={0}".format(ident)

    def append(self, ident, period, value):
        """Append one ordered observation and journal the mutation."""
        series = self.registry.get(ident)
        if series is None:
            return "ERR NOTFOUND"
        if not domain.can_append(series, period):
            return "ERR ORDER"
        status = domain.append_point(series, period, value)
        if status != "OK":
            return status
        self.journal.record("APPEND", ident, period, value, "")
        return "OK APPEND id={0} period={1} value={2} count={3}".format(
            ident, period, value, len(series.points))

    def remove(self, ident, period):
        """Remove an observation, or an entire series when period is None."""
        series = self.registry.get(ident)
        if series is None:
            return "ERR NOTFOUND"
        if period is None:
            self.registry.remove(ident)
            self.journal.record("REMOVE_SERIES", ident, 0, 0, "")
            return "OK REMOVE id={0} scope=series".format(ident)
        index = domain.find_index(series, period)
        if index < 0:
            return "ERR NOTFOUND"
        domain.remove_point(series, period)
        self.journal.record("REMOVE_POINT", ident, period, 0, "")
        return "OK REMOVE id={0} period={1} remaining={2}".format(
            ident, period, len(series.points))

    def trend(self, ident, window):
        """Compute a slope in basis points over a trailing window."""
        series = self.registry.get(ident)
        if series is None:
            return "ERR NOTFOUND"
        selected = domain.window_points(series, window)
        if len(selected) < 2:
            return "ERR EMPTY"
        first = selected[0]
        last = selected[-1]
        delta = last[1] - first[1]
        span = last[0] - first[0]
        if span <= 0:
            return "ERR RANGE"
        magnitude = abs(delta) * 10000 // span
        slope = magnitude if delta >= 0 else -magnitude
        direction = "up" if delta > 0 else ("down" if delta < 0 else "flat")
        return ("OK TREND id={0} n={1} first={2}:{3} last={4}:{5} "
                "delta={6} span={7} slope_bp={8} direction={9}").format(
                    ident, len(selected), first[0], first[1], last[0], last[1],
                    delta, span, slope, direction)

    def rollback(self, steps):
        """Drop the newest journal entries and replay remaining history."""
        actual = self.journal.trim(steps)
        self.registry.clear()
        self.journal.replay(self.registry)
        return "OK ROLLBACK steps={0} remaining={1} series={2}".format(
            actual, self.journal.depth(), self.registry.count())

    def snapshot(self):
        """Build the query view consumed by rank and report."""
        return RegistrySnapshot(self.registry)
