"""Transaction journal: snapshot recording and inverse replay."""

import domain


class JournalLog:
    """LIFO stack of pre-mutation vehicle snapshots."""

    def __init__(self):
        self._entries = []

    def __len__(self):
        return len(self._entries)

    def record(self, vid, before):
        """Push a snapshot taken immediately before a successful mutation."""
        self._entries.append((vid, before))

    def remaining(self):
        """Number of snapshots still available for rollback."""
        return len(self._entries)

    def replay(self, limit, repo):
        """Pop `limit` snapshots newest-first, restoring each prior state."""
        restored = 0
        while restored < limit:
            if not self._entries:
                break
            vid, before = self._entries.pop()
            if isinstance(before, domain.Vehicle):
                repo.replace(before.clone())
            else:
                repo.drop(vid)
            restored += 1
        return restored
