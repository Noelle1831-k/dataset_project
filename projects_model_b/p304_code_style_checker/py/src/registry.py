"""Indexed repository for audit entities and aggregate state inspection."""

from domain import FileRecord


class Registry:
    """Insertion-ordered entity map with explicit capture and restore."""

    def __init__(self):
        self._items = {}
        self._order = []

    def add(self, record):
        """Insert a new record, preserving registration order."""
        self._items[record.file_id] = record
        self._order.append(record.file_id)

    def get(self, file_id):
        """Look up a file without raising on absence."""
        return self._items.get(file_id)

    def remove(self, file_id):
        """Delete a record and return whether it existed."""
        if file_id not in self._items:
            return False
        del self._items[file_id]
        self._order = [item for item in self._order if item != file_id]
        return True

    def records(self):
        """Return live records in their original insertion order."""
        return [self._items[file_id] for file_id in self._order]

    def count(self):
        """Count every registered entity, including pending files."""
        return len(self._items)

    def audited(self):
        """Return only files that have at least one completed audit."""
        return [record for record in self.records() if record.audits > 0]

    def capture(self):
        """Create a detached state image for the journal."""
        return {"order": list(self._order), "items": [record.clone() for record in self.records()]}

    def restore(self, state):
        """Replace the live index from a previously captured image."""
        self._items = {record.file_id: record.clone() for record in state["items"]}
        self._order = list(state["order"])
