"""Stateful note mutations, policy checks and journaled undo."""

import domain
import lexer
from journal import ADD, DELETE, EDIT, JournalLog
from registry import Registry

RANGE_ERR = "ERR RANGE"
BAD_ERR = "ERR BAD_ARG"


class OperationEngine:
    """Coordinates the repository and journal for all write commands."""

    def __init__(self, registry, journal):
        self.registry: Registry = registry
        self.journal: JournalLog = journal

    def _integer(self, token):
        try:
            return lexer.decode_int(token), ""
        except lexer.LexError:
            return None, BAD_ERR

    def add(self, args):
        """Create a note or return a precise domain error."""
        note_id, err = self._integer(args[0])
        priority, perr = self._integer(args[4])
        if err or perr:
            return False, [BAD_ERR]
        if not domain.note_fields_ok(args[1], args[2], args[3], priority):
            return False, [BAD_ERR]
        note = domain.make_note(note_id, args[1], args[2], args[3], priority)
        if note is None:
            return False, [RANGE_ERR]
        if self.registry.was_used(note.id):
            return False, ["ERR EXISTS"]
        self.registry.add(note)
        self.journal.record(ADD, note)
        return True, [f"OK id={note.id} notebook={note.notebook} title={note.title} priority={note.priority} rev=1"]

    def edit(self, args):
        """Replace fields and store the pre-edit snapshot."""
        note_id, err = self._integer(args[0])
        priority, perr = self._integer(args[3])
        if err or perr:
            return False, [BAD_ERR]
        if not domain.note_fields_ok("placeholder", args[1], args[2], priority):
            return False, [BAD_ERR]
        old = self.registry.get(note_id)
        if old is None:
            return False, ["ERR NOT_FOUND"]
        updated = domain.edited_note(old, args[1], args[2], priority)
        if updated is None:
            return False, [RANGE_ERR]
        self.journal.record(EDIT, old)
        self.registry.replace(updated)
        return True, [f"OK id={updated.id} priority={updated.priority} rev={updated.rev}"]

    def delete(self, args):
        """Delete a live note while retaining its snapshot."""
        note_id, err = self._integer(args[0])
        if err:
            return False, [BAD_ERR]
        old = self.registry.get(note_id)
        if old is None:
            return False, ["ERR NOT_FOUND"]
        self.registry.remove(note_id)
        self.journal.record(DELETE, old)
        return True, [f"OK id={note_id} deleted=1"]

    def undo(self, args):
        """Replay the newest journal entries in reverse order."""
        steps, err = self._integer(args[0])
        if err:
            return False, [BAD_ERR]
        if not domain.MIN_STEPS <= steps <= domain.MAX_STEPS:
            return False, [RANGE_ERR]
        if not self.journal.can_replay(steps):
            return False, ["ERR EMPTY"]
        for _ in range(steps):
            entry = self.journal.pop()
            if entry.kind == ADD:
                self.registry.remove(entry.note.id)
            elif entry.kind == EDIT:
                self.registry.replace(entry.note)
            elif entry.kind == DELETE:
                self.registry.restore(entry.note)
        return True, [f"OK undone={steps} size={self.registry.size()}"]
