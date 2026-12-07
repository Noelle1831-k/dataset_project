"""Journaled state mutations and rollback orchestration."""
from domain import DomainError, checked_song
from lexer import enforce_keys, read_int, text_field

EDITABLE = ("title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating")
REGISTER_KEYS = ("id", "title", "artist", "genre", "mood",
                 "bpm", "duration", "energy", "rating")


class OperationEngine:
    """Command-level mutations that preserve entity and journal invariants."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create one fully specified song."""
        enforce_keys(fields, REGISTER_KEYS, REGISTER_KEYS)
        song_id = text_field(fields, "id")
        values = {
            "id": song_id,
            "title": text_field(fields, "title"),
            "artist": text_field(fields, "artist"),
            "genre": text_field(fields, "genre"),
            "mood": text_field(fields, "mood"),
            "bpm": read_int(fields, "bpm", 40, 200, required=True),
            "duration": read_int(fields, "duration", 10, 600, required=True),
            "energy": read_int(fields, "energy", 0, 100, required=True),
            "rating": read_int(fields, "rating", 0, 100, required=True),
        }
        if self.registry.contains(song_id):
            raise DomainError("DUPLICATE")
        song = checked_song(values)
        self.registry.put(song)
        self.journal.record("REGISTER", song.id, None)
        return "OK REGISTER id=" + song.id

    def update(self, fields):
        """Patch one song atomically and journal its prior snapshot."""
        if "id" not in fields or len(fields) < 2:
            raise DomainError("SYNTAX")
        allowed = ("id",) + EDITABLE
        enforce_keys(fields, allowed)
        song_id = text_field(fields, "id")
        song = self.registry.get(song_id)
        if song is None:
            raise DomainError("NOT_FOUND")
        edited = song
        count = 0
        for field in EDITABLE:
            if field not in fields:
                continue
            if field in ("title", "artist"):
                value = text_field(fields, field)
            elif field == "genre":
                value = text_field(fields, field)
            elif field == "mood":
                value = text_field(fields, field)
            elif field == "bpm":
                value = read_int(fields, field, 40, 200, required=True)
            elif field == "duration":
                value = read_int(fields, field, 10, 600, required=True)
            else:
                value = read_int(fields, field, 0, 100, required=True)
            edited = edited.edited(field, value)
            count += 1
        self.journal.record("UPDATE", song_id, song)
        self.registry.put(edited)
        return "OK UPDATE id=%s fields=%d" % (song_id, count)

    def remove(self, fields):
        """Delete a song while retaining its complete restoration snapshot."""
        enforce_keys(fields, ("id",), ("id",))
        song_id = text_field(fields, "id")
        song = self.registry.get(song_id)
        if song is None:
            raise DomainError("NOT_FOUND")
        self.registry.remove(song_id)
        self.journal.record("REMOVE", song_id, song)
        return "OK REMOVE id=" + song_id

    def rollback(self, fields):
        """Rewind the requested number of journal transactions."""
        enforce_keys(fields, ("steps",), ("steps",))
        steps = read_int(fields, "steps", 1, 1000, required=True)
        reverted = self.journal.replay(self.registry, steps)
        return "ROLLBACK reverted=%d remaining=%d" % (
            reverted, self.journal.remaining(),
        )


def genre_or_mood(value):
    """Shared enum guard for callers that decode tokens outside REGISTER."""
    return value in GENRES or value in MOODS
