"""Stateful note mutations, collaboration policy and revision rollback."""
from domain import ACTIVE, make_note, size_policy
from lexer import Fail, MAX_WORDS


class OperationEngine:
    """Coordinates repository mutations with journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, note_id, owner, words, tag):
        if self.registry.contains(note_id):
            raise Fail("EXISTS")
        note = make_note(note_id, owner, words, tag)
        self.registry.add(note)
        self.journal.record(note, owner, "create")
        return "OK CREATE id=%s version=1 size=%s" % (note_id, size_policy(words))

    def edit(self, note_id, delta, actor):
        note = self.registry.lookup(note_id)
        if delta == 0:
            raise Fail("STATE")
        target = note.words + delta
        if target < 0 or target > MAX_WORDS:
            raise Fail("RANGE")
        self.registry.set_content(note, target, note.tag, note.owner)
        note.version += 1
        self.journal.record(note, actor, "edit")
        return "OK EDIT id=%s version=%d words=%d delta=%d size=%s" % (
            note_id, note.version, target, delta, size_policy(target))

    def share(self, note_id, actor):
        note = self.registry.lookup(note_id)
        note.add_collaborator(actor)
        self.journal.event(note, actor, "share")
        return "OK SHARE id=%s collaborators=%d" % (note_id, len(note.collaborators))

    def remove(self, note_id):
        note = self.registry.lookup(note_id)
        self.registry.tombstone(note)
        self.journal.event(note, note.owner, "remove")
        return "OK REMOVE id=%s revisions=%d" % (note_id, self.journal.count(note_id))

    def restore(self, note_id, version):
        note = self.registry.lookup(note_id, include_deleted=True)
        old = self.journal.select_revision(note, version)
        was_deleted = not note.is_active()
        if was_deleted:
            note.words = old.words
            note.tag = old.tag
            note.owner = old.owner
            note.collaborators = list(old.collaborators)
            note.status = ACTIVE
            self.registry.revive(note)
        else:
            self.registry.set_content(note, old.words, old.tag, old.owner)
            note.collaborators = list(old.collaborators)
        note.version += 1
        self.journal.record(note, old.actor, "restore")
        return "OK RESTORE id=%s version=%d from=%d words=%d" % (
            note_id, note.version, version, note.words)
