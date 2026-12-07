"""Stateful register, update, remove and rollback policies."""
from domain import build_song
from lexer import LexError, text_arg, int_arg, reject_unknown

REGISTER_FIELDS = {"id", "title", "artist", "genre", "bpm", "theme", "lyrics"}
UPDATE_FIELDS = {"id", "title", "artist", "genre", "bpm", "theme", "lyrics"}


class OperationEngine:
    """Coordinates validation, repository changes and journaling."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        reject_unknown(fields, REGISTER_FIELDS)
        song = build_song(fields)
        if self.registry.has(song.sid):
            raise LexError("DUPLICATE")
        if self.registry.full():
            raise LexError("LIMIT")
        self.journal.record(None, song.sid)
        self.registry.put(song)
        return ["OK REGISTER id=" + song.sid]

    def update(self, fields):
        reject_unknown(fields, UPDATE_FIELDS)
        sid = text_arg(fields, "id", limit=20)
        if set(fields) == {"id"}:
            raise LexError("ARG")
        old = self.registry.get(sid)
        if old is None:
            raise LexError("NOT_FOUND")
        song = build_song(fields, old)
        self.journal.record(old, sid)
        self.registry.put(song)
        return ["OK UPDATE id=" + sid]

    def remove(self, fields):
        reject_unknown(fields, {"id"})
        sid = text_arg(fields, "id", limit=20)
        old = self.registry.get(sid)
        if old is None:
            raise LexError("NOT_FOUND")
        self.journal.record(old, sid)
        self.registry.remove(sid)
        return ["OK REMOVE id=" + sid]

    def rollback(self, fields):
        reject_unknown(fields, {"steps"})
        steps = int_arg(fields, "steps", 1, 64)
        restored, remaining = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK restored=%d remaining=%d" % (restored, remaining)]
