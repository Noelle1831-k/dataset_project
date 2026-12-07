"""Indexed repository for notebook notes and graph queries."""


class Registry:
    """Owns the authoritative note map and exposes lookup helpers."""

    def __init__(self):
        self.notes = {}

    def has(self, note_id):
        """Check whether a note id is registered."""
        return note_id in self.notes

    def get(self, note_id):
        """Return a note or None without raising."""
        return self.notes.get(note_id)

    def add(self, note):
        """Insert a new entity."""
        self.notes[note.note_id] = note
        return note

    def remove(self, note_id):
        """Drop an entity and return it."""
        return self.notes.pop(note_id, None)

    def restore(self, snapshot):
        """Replace all state with an independent journal snapshot."""
        self.notes = snapshot

    def count(self):
        """Count registered notes."""
        return len(self.notes)

    def degree(self, note_id):
        """Return the number of unique incident links."""
        note = self.get(note_id)
        return len(note.links) if note is not None else 0

    def neighbors(self, note_id):
        """Return a sorted list of adjacent ids."""
        note = self.get(note_id)
        if note is None:
            return []
        return sorted(note.links)

    def ids(self):
        """List all ids in deterministic lexical order."""
        return sorted(self.notes.keys())
