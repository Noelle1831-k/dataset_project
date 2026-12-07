"""Revision snapshots and append-only transaction history."""
from dataclasses import dataclass

from lexer import Fail

MAX_REVISIONS = 1000000


@dataclass(frozen=True)
class Revision:
    """One immutable content snapshot in a note's timeline."""
    version: int
    words: int
    tag: str
    owner: str
    collaborators: tuple
    actor: str
    action: str


class JournalLog:
    """Stores snapshots per note and audit events in deterministic order."""

    def __init__(self):
        self._history = {}
        self._events = []
        self._serial = 0

    def record(self, note, actor, action):
        if note.version > MAX_REVISIONS:
            raise Fail("RANGE")
        revision = Revision(note.version, note.words, note.tag, note.owner,
                            tuple(sorted(note.collaborators)), actor, action)
        self._history.setdefault(note.note_id, []).append(revision)
        self._serial += 1
        self._events.append((self._serial, note.note_id, action, note.version))
        return revision

    def event(self, note, actor, action):
        """Record an audit event that does not create a content revision."""
        self._serial += 1
        self._events.append((self._serial, note.note_id, action, note.version))

    def revisions(self, note_id):
        return list(self._history.get(note_id, []))

    def count(self, note_id):
        return len(self._history.get(note_id, []))

    def select_revision(self, note, version):
        """Resolve a usable rollback target and reject no-op restores."""
        if version < 1:
            raise Fail("RANGE")
        if version > note.version:
            raise Fail("NOT_FOUND")
        if version == note.version:
            raise Fail("STATE")
        for revision in self._history.get(note.note_id, []):
            if revision.version == version:
                return revision
        raise Fail("NOT_FOUND")

    def event_total(self):
        return len(self._events)
