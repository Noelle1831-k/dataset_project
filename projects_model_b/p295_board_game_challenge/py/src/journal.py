"""Transaction history and snapshot replay for challenge moves."""

class JournalLog:
    def __init__(self):
        self._history = {}
        self._depth = {}

    def record(self, cid, snapshot):
        self._history.setdefault(cid, []).append(dict(snapshot))
        self._depth[cid] = self._depth.get(cid, 0) + 1

    def rollback(self, cid):
        entries = self._history.get(cid, [])
        if not entries:
            return None
        snapshot = entries.pop()
        self._depth[cid] = len(entries)
        return snapshot

    def depth(self, cid):
        return self._depth.get(cid, 0)

    def has_history(self, cid):
        return bool(self._history.get(cid))

    def discard(self, cid):
        self._history.pop(cid, None)
        self._depth.pop(cid, None)
