"""Indexed note repository with aggregate mutation counters."""
from domain import clone_note


class Registry:
    """Map-backed entity store whose snapshots are fully detached copies."""

    def __init__(self):
        self.notes = {}
        self.next_id = 1
        self.created = 0
        self.updated = 0
        self.removed = 0

    def allocate_id(self):
        """Reserve the next monotonic identifier."""
        note_id = self.next_id
        self.next_id += 1
        return note_id

    def add(self, note):
        """Insert a detached note and update aggregate counters."""
        self.notes[note.note_id] = clone_note(note)
        self.created += 1

    def get(self, note_id):
        """Look up a live note by primary identifier."""
        return self.notes.get(note_id)

    def replace(self, note):
        """Store a replacement record without changing its key."""
        self.notes[note.note_id] = clone_note(note)
        self.updated += 1

    def remove(self, note_id):
        """Delete a note if present and count the successful removal."""
        if note_id in self.notes:
            del self.notes[note_id]
            self.removed += 1
            return True
        return False

    def all_notes(self):
        """Return records ordered by id, the canonical scan order."""
        return [self.notes[key] for key in sorted(self.notes)]

    def snapshot(self):
        """Capture complete state before a mutation."""
        return {
            "notes": {key: clone_note(self.notes[key]) for key in self.notes},
            "next_id": self.next_id,
            "created": self.created,
            "updated": self.updated,
            "removed": self.removed,
        }

    def restore(self, state):
        """Replace live state from a detached journal frame."""
        self.notes = {key: clone_note(state["notes"][key])
                      for key in state["notes"]}
        self.next_id = state["next_id"]
        self.created = state["created"]
        self.updated = state["updated"]
        self.removed = state["removed"]
