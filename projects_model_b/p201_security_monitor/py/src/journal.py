"Transaction log with snapshot recording and rollback replay."

import domain


class JournalLog:
    """Stack of pre-mutation table snapshots."""

    def __init__(self):
        self._entries = []

    def record(self, action, flow_id, snapshot):
        """Push one undo frame before a mutation is applied."""
        frames = [(key, domain.clone_flow(flow)) for key, flow in snapshot]
        self._entries.append({"action": action, "id": flow_id, "frames": frames})
        return len(self._entries)

    def depth(self):
        return len(self._entries)

    def is_empty(self):
        return not self._entries

    def rollback(self):
        """Pop the newest frame; None when the journal is empty."""
        if not self._entries:
            return None
        return self._entries.pop()

    def replay_targets(self):
        """Identifiers of pending undo frames, newest first."""
        return [entry["id"] for entry in reversed(self._entries)]

    def clear(self):
        self._entries = []
        return self
