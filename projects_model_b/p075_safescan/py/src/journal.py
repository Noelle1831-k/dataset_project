"""Snapshot journal for rollback replay."""

from domain import MAX_JOURNAL


class JournalLog:
    """Bounded stack of pre-mutation registry snapshots."""

    def __init__(self):
        self._snaps = []

    def depth(self):
        return len(self._snaps)

    def clear(self):
        self._snaps = []

    def record(self, snap):
        """Push a pre-mutation snapshot, dropping the oldest when full."""
        self._snaps.append(snap)
        if len(self._snaps) > MAX_JOURNAL:
            del self._snaps[0]

    def rewind(self, steps):
        """Return the snapshot `steps` mutations back, or None."""
        if steps < 1 or steps > len(self._snaps):
            return None
        index = len(self._snaps) - steps
        target = self._snaps[index]
        del self._snaps[index:]
        return target

    def describe(self, steps, records):
        """Canonical ROLLBACK acknowledgement line."""
        return "OK ROLLBACK %d restored=%d depth=%d" % (steps, records, len(self._snaps))


def replay(reg, journal, steps):
    """Restore the registry `steps` mutations back; None when impossible."""
    snap = journal.rewind(steps)
    if snap is None:
        return None
    reg.restore(snap)
    return snap
