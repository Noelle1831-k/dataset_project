"""Transactional journal: snapshot recording and reverse replay."""

import domain


class Journal:
    """Append-only stack of (device_id, prior_state_or_None) entries."""

    __slots__ = ("entries", "replays", "dropped")

    def __init__(self):
        self.entries = []
        self.replays = 0
        self.dropped = 0

    def record(self, dev_id, prior_state):
        """Push one snapshot; prior_state is None for a brand-new device."""
        self.entries.append((dev_id, prior_state))
        return len(self.entries)

    def depth(self):
        """Number of replayable snapshots still on the stack."""
        return len(self.entries)

    def is_empty(self):
        """True when nothing can be rolled back."""
        return not self.entries

    def take_back(self, steps):
        """Pop the newest `steps` entries, returning them newest-first."""
        taken = []
        for _ in range(steps):
            if not self.entries:
                break
            taken.append(self.entries.pop())
            self.dropped += 1
        self.replays += 1
        return taken


def replay(journal, registry, steps):
    """Apply the newest snapshots back onto the registry, newest first."""
    taken = journal.take_back(steps)
    for dev_id, state in taken:
        if state is None:
            registry.remove(dev_id)
        else:
            registry.restore(domain.from_state(state))
    return len(taken)
