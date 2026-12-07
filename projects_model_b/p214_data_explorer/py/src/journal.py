"""Transactional history and reverse-replay helpers."""

from domain import build_observation


class JournalLog:
    """A stack of reversible mutations shared across all datasets."""

    __slots__ = ("entries", "recorded_total", "replayed_total")

    def __init__(self):
        self.entries = []
        self.recorded_total = 0
        self.replayed_total = 0

    def record(self, kind, payload):
        """Push one mutation description onto the history stack."""
        self.entries.append((kind, payload))
        self.recorded_total += 1

    def size(self):
        """Number of currently reversible entries."""
        return len(self.entries)

    def pop_last(self):
        """Remove and return the newest history entry."""
        return self.entries.pop()

    def apply_undo(self, entry, repo):
        """Replay one reverse mutation and report whether it applied."""
        kind, payload = entry
        if kind == "register":
            dataset_id = payload[0]
            removed = repo.remove(dataset_id)
            if removed is None:
                return False
            self.replayed_total += 1
            return True
        if kind == "append":
            dataset_id, key = payload
            dataset = repo.get(dataset_id)
            if dataset is None:
                return False
            dataset.discard(key)
            self.replayed_total += 1
            return True
        if kind == "update":
            dataset_id, key, old_value, old_tag = payload
            dataset = repo.get(dataset_id)
            if dataset is None or dataset.get(key) is None:
                return False
            dataset.get(key).value = old_value
            dataset.get(key).tag = old_tag
            self.replayed_total += 1
            return True
        if kind == "remove":
            dataset_id, key, value, tag = payload
            dataset = repo.get(dataset_id)
            if dataset is None:
                return False
            dataset.rows[key] = build_observation(key, value, tag)
            self.replayed_total += 1
            return True
        return False
