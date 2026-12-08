"""Undo history built from typed pre-mutation entity snapshots."""

MAX_HISTORY = 4096


class Snapshot:
    """One reversible change to either a preset or an image record."""

    def __init__(self, kind, key, existed, payload):
        self.kind = kind
        self.key = key
        self.existed = existed
        self.payload = payload


class JournalLog:
    """LIFO transaction log with exact entity restoration."""

    def __init__(self, repository):
        self.repository = repository
        self.entries = []

    def size(self):
        return len(self.entries)

    def record_filter(self, filter_id):
        """Capture a preset before it is created or replaced."""
        if len(self.entries) >= MAX_HISTORY:
            return False
        current = self.repository.get_filter(filter_id)
        payload = None if current is None else current.clone()
        self.entries.append(Snapshot("filter", filter_id, current is not None, payload))
        return True

    def record_image(self, image_id):
        """Capture an image, including its ordered layers, before mutation."""
        if len(self.entries) >= MAX_HISTORY:
            return False
        current = self.repository.get_image(image_id)
        payload = None if current is None else current.clone()
        self.entries.append(Snapshot("image", image_id, current is not None, payload))
        return True

    def undo_one(self):
        """Restore one snapshot and return True when an entry was consumed."""
        if not self.entries:
            return False
        snapshot = self.entries.pop()
        if snapshot.kind == "filter":
            self.repository.drop_filter(snapshot.key)
            if snapshot.existed and snapshot.payload is not None:
                self.repository.put_filter(snapshot.payload.clone())
        else:
            self.repository.drop_image(snapshot.key)
            if snapshot.existed and snapshot.payload is not None:
                self.repository.put_image(snapshot.payload.clone())
        return True

    def rollback(self, steps):
        """Undo at most the requested number of entries."""
        undone = 0
        while undone < steps and self.undo_one():
            undone += 1
        return undone
