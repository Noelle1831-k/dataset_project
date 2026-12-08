"""Stateful timer operations, policy checks, and alert triggers."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain
import metrics
import search
from journal import JournalLog
from lexer import LexError
from registry import Registry


class OperationEngine:
    """Coordinates the registry, journal, and domain transitions."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.commands = 0
        self.ticks = 0
        self.rollbacks = 0

    def _require(self, ident):
        timer = self.registry.get(ident)
        if timer is None:
            raise LexError("NOT_FOUND", "id=" + ident)
        return timer

    def register(self, ident, phase, turns, budget, alert):
        """Create one timer and record an insertion pre-image."""
        timer = domain.Timer(ident, phase, turns, budget, alert)
        if not self.registry.add(timer):
            raise LexError("DUP", "id=" + ident)
        self.journal.record("REGISTER", ident, None)
        self.commands += 1
        return ["OK REGISTER id=%s phase=%s turns=%d budget=%d alert=%d"
                % (ident, phase, turns, budget, alert)]

    def tick(self, ident, seconds):
        """Consume seconds, emitting an alert before the acknowledgement."""
        timer = self._require(ident)
        before = domain.snapshot(timer)
        outcome = domain.consume(timer, seconds)
        if outcome is None:
            raise LexError("STATE", "id=" + ident)
        _ended, alerted = outcome
        self.journal.record("TICK", ident, before)
        self.commands += 1
        self.ticks += 1
        lines = []
        if alerted:
            lines.append("ALERT id=%s remaining=%d" % (ident, domain.remaining(timer)))
        lines.append("OK TICK id=%s used=%d remaining=%d turns=%d state=%s"
                     % (ident, timer.used, domain.remaining(timer),
                        timer.turns, timer.status))
        return lines

    def hold(self, ident):
        """Pause a timer and journal the transition."""
        timer = self._require(ident)
        before = domain.snapshot(timer)
        if not domain.hold(timer):
            raise LexError("STATE", "id=" + ident)
        self.journal.record("HOLD", ident, before)
        self.commands += 1
        return ["OK HOLD id=%s state=%s" % (ident, timer.status)]

    def resume(self, ident):
        """Resume a paused timer and journal the transition."""
        timer = self._require(ident)
        before = domain.snapshot(timer)
        if not domain.resume(timer):
            raise LexError("STATE", "id=" + ident)
        self.journal.record("RESUME", ident, before)
        self.commands += 1
        return ["OK RESUME id=%s state=%s" % (ident, timer.status)]

    def next_turn(self, ident):
        """Close the current turn explicitly."""
        timer = self._require(ident)
        before = domain.snapshot(timer)
        if not domain.end_turn(timer):
            raise LexError("STATE", "id=" + ident)
        self.journal.record("NEXT", ident, before)
        self.commands += 1
        return ["OK NEXT id=%s turns=%d state=%s"
                % (ident, timer.turns, timer.status)]

    def rollback(self, count):
        """Undo the last count mutating commands in reverse order."""
        if count < 1:
            raise LexError("ARG", "range=n")
        batch = self.journal.take(count)
        if batch is None:
            raise LexError("RANGE", "n=%d" % count)
        for entry in reversed(batch):
            self.registry.restore_entry(entry["ident"], entry["before"])
        self.rollbacks += 1
        self.commands += 1
        return ["OK ROLLBACK n=%d restored=%d timers=%d"
                % (count, len(batch), self.registry.size())]

    def filter(self, phase, state, alert):
        """Run the predicate scan and render a sorted row block."""
        rows = search.select(self.registry.sorted_items(), phase, state, alert)
        return metrics.render_filter(rows)

    def rank(self, limit, phase):
        """Render the top-K leaderboard by remaining seconds."""
        rows = search.top_k(self.registry.sorted_items(), limit, phase)
        return metrics.render_rank(rows)

    def report(self, ident):
        """Render the full detail record for one timer."""
        timer = self._require(ident)
        return ["REPORT id=%s phase=%s state=%s turns=%d used=%d budget=%d "
                "alert=%d elapsed=%d alerts=%d flagged=%s"
                % (timer.ident, timer.phase, timer.status, timer.turns,
                   timer.used, timer.budget, timer.alert, timer.elapsed,
                   timer.alerts, "yes" if timer.flagged else "no")]

    def stats(self):
        """Render the deterministic aggregate rollup."""
        return metrics.render_stats(self.registry.sorted_items(),
                                    self.ticks, self.rollbacks)
