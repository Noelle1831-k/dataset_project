"""Indexed repository for notes, preserving historically allocated identifiers."""

from domain import Note


class Registry:
    """Map-backed note store with O(1) lookups and ever-used id tracking."""

    def __init__(self):
        self._notes = {}
        self._used_ids = set()
        self._notebooks = {}

    def add(self, note):
        """Insert a never-before-used note id."""
        if note.id in self._used_ids:
            return False
        self._notes[note.id] = note
        self._used_ids.add(note.id)
        self._notebooks.setdefault(note.notebook, 0)
        self._notebooks[note.notebook] += 1
        return True

    def restore(self, note):
        """Restore a snapshot without allocating a new identifier."""
        if note.id in self._notes:
            return False
        self._notes[note.id] = note
        self._used_ids.add(note.id)
        self._notebooks[note.notebook] = self._notebooks.get(note.notebook, 0) + 1
        return True

    def replace(self, note):
        """Replace an existing id with a newer immutable revision."""
        if note.id not in self._notes:
            return False
        self._notes[note.id] = note
        return True

    def get(self, note_id):
        """Return a note or None when the id is absent."""
        return self._notes.get(note_id)

    def contains(self, note_id):
        """Whether the id is currently live."""
        return note_id in self._notes

    def was_used(self, note_id):
        """Whether an id was ever allocated, including deleted entries."""
        return note_id in self._used_ids

    def remove(self, note_id):
        """Remove and return a note snapshot, or None."""
        note = self._notes.pop(note_id, None)
        if note is not None:
            self._notebooks[note.notebook] -= 1
        return note

    def size(self):
        """Number of currently stored notes."""
        return len(self._notes)

    def all_notes(self):
        """Stable id-ordered view of live notes."""
        return [self._notes[key] for key in sorted(self._notes)]

    def notebook_count(self, name):
        """Live count for one notebook, used by aggregate reporting."""
        return self._notebooks.get(name, 0)
