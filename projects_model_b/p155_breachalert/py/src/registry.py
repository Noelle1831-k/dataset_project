"""Indexed finding repository with aggregate and snapshot support."""

import domain


class Registry:
    """Primary store keyed by finding ID with a monotonic sequence counter."""

    def __init__(self):
        self.items = {}
        self.next_seq = 1
        self.alert_count = 0

    def get(self, ident):
        return self.items.get(ident)

    def __len__(self):
        return len(self.items)

    def add(self, finding):
        """Insert a finding, allocating its deterministic creation sequence."""
        if finding.ident in self.items:
            return False
        finding.seq = self.next_seq
        self.next_seq += 1
        self.items[finding.ident] = finding
        if finding.alert:
            self.alert_count += 1
        return True

    def replace(self, finding, old_alert):
        """Commit an updated finding and maintain the active alert counter."""
        self.items[finding.ident] = finding
        self.alert_count += int(finding.alert) - int(old_alert)
        if self.alert_count < 0:
            self.alert_count = 0

    def remove(self, ident):
        """Remove a finding and adjust aggregate alert state."""
        finding = self.items.pop(ident, None)
        if finding is None:
            return None
        if finding.alert:
            self.alert_count -= 1
        return finding

    def sorted_items(self):
        return sorted(self.items.values(), key=lambda item: item.ident)

    def status_counts(self):
        counts = {status: 0 for status in domain.STATUSES}
        for finding in self.items.values():
            counts[finding.status] = counts.get(finding.status, 0) + 1
        return counts

    def snapshot(self):
        """Return a detached state tuple suitable for journal replay."""
        return (self.next_seq, self.alert_count,
                {key: value.copy() for key, value in self.items.items()})

    def restore(self, state):
        """Replace current state with a previously captured snapshot."""
        self.next_seq, self.alert_count, items = state
        self.items = {key: value.copy() for key, value in items.items()}

    def all_scores(self):
        return [finding.score for finding in self.items.values()]
