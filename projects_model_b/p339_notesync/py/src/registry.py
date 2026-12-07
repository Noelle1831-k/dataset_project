"""Indexed in-memory repository for notebook records."""


class Registry:
    """Owns notes plus owner/tag indexes and active aggregate counters."""

    def __init__(self):
        self._notes = {}
        self._owners = {}
        self._tags = {}
        self._active = 0
        self._deleted = 0
        self._words = 0

    def _attach(self, note):
        self._owners.setdefault(note.owner, set()).add(note.note_id)
        self._tags.setdefault(note.tag, set()).add(note.note_id)

    def _detach(self, note):
        owner_set = self._owners.get(note.owner)
        if owner_set is not None:
            owner_set.discard(note.note_id)
        tag_set = self._tags.get(note.tag)
        if tag_set is not None:
            tag_set.discard(note.note_id)

    def add(self, note):
        if note.note_id in self._notes:
            from lexer import Fail
            raise Fail("EXISTS")
        self._notes[note.note_id] = note
        self._attach(note)
        self._active += 1
        self._words += note.words

    def lookup(self, note_id, include_deleted=False):
        note = self._notes.get(note_id)
        if note is None or (not include_deleted and not note.is_active()):
            from lexer import Fail
            raise Fail("NOT_FOUND")
        return note

    def contains(self, note_id):
        return note_id in self._notes

    def tombstone(self, note):
        self._detach(note)
        note.status = "deleted"
        self._active -= 1
        self._deleted += 1
        self._words -= note.words

    def revive(self, note):
        self._attach(note)
        note.status = "active"
        self._active += 1
        self._deleted -= 1
        self._words += note.words

    def set_content(self, note, words, tag, owner):
        if tag != note.tag or owner != note.owner:
            self._detach(note)
            note.tag, note.owner = tag, owner
            self._attach(note)
        self._words += words - note.words
        note.words = words

    def active_notes(self):
        return [self._notes[key] for key in sorted(self._notes)
                if self._notes[key].is_active()]

    def owner_notes(self, owner):
        keys = self._owners.get(owner, set())
        return [self._notes[key] for key in sorted(keys)
                if self._notes[key].is_active()]

    def counters(self):
        return {
            "active": self._active,
            "deleted": self._deleted,
            "owners": len([key for key, value in self._owners.items() if value]),
            "words": self._words,
        }
