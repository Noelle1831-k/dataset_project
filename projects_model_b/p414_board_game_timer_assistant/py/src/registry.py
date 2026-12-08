"""Indexed timer repository with aggregate counters."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain


class Registry:
    """Dictionary-backed timer index keyed by identifier."""

    def __init__(self):
        self.index = {}

    def add(self, timer):
        """Insert a timer; return False when the identifier already exists."""
        if timer.ident in self.index:
            return False
        self.index[timer.ident] = timer
        return True

    def get(self, ident):
        """Look up a timer by identifier, or None."""
        return self.index.get(ident)

    def restore_entry(self, ident, data):
        """Apply one journal snapshot: None removes, otherwise replaces."""
        if data is None:
            self.index.pop(ident, None)
        else:
            self.index[ident] = domain.restore(data)

    def sorted_items(self):
        """Timers in stable identifier order."""
        return [self.index[key] for key in sorted(self.index)]

    def size(self):
        return len(self.index)

    def counts(self):
        """Status counters plus the alert total."""
        result = {domain.ACTIVE: 0, domain.PAUSED: 0, domain.FINISHED: 0}
        alerts = 0
        for timer in self.index.values():
            result[timer.status] = result.get(timer.status, 0) + 1
            alerts += timer.alerts
        result["alerts"] = alerts
        return result
