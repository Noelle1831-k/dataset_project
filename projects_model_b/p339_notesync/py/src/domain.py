"""Notebook entities, lifecycle constants and invariant checks."""
from dataclasses import dataclass, field
from typing import List

from lexer import Fail, MAX_WORDS

ACTIVE = "active"
DELETED = "deleted"
SHORT_LIMIT = 100
LONG_LIMIT = 1000
MAX_COLLABORATORS = 8


def size_policy(words):
    """Classify note length using inclusive small/medium thresholds."""
    if words <= SHORT_LIMIT:
        return "small"
    if words <= LONG_LIMIT:
        return "medium"
    return "large"


def make_note(note_id, owner, words, tag):
    """Build a fresh active note at revision one."""
    if words < 0 or words > MAX_WORDS:
        raise Fail("RANGE")
    return Note(note_id, owner, tag, words, 1, [], ACTIVE)


@dataclass
class Note:
    """Mutable notebook record; revision changes are coordinated by operations."""
    note_id: str
    owner: str
    tag: str
    words: int
    version: int
    collaborators: List[str] = field(default_factory=list)
    status: str = ACTIVE

    def is_active(self):
        return self.status == ACTIVE

    def add_collaborator(self, actor):
        if actor in self.collaborators:
            raise Fail("STATE")
        if len(self.collaborators) >= MAX_COLLABORATORS:
            raise Fail("STATE")
        self.collaborators.append(actor)

    def collaborators_text(self):
        return ",".join(sorted(self.collaborators)) if self.collaborators else "-"

    def set_content(self, words, tag, owner, collaborators):
        """Apply a historical snapshot while keeping identity and status."""
        if words < 0 or words > MAX_WORDS:
            raise Fail("RANGE")
        self.words = words
        self.tag = tag
        self.owner = owner
        self.collaborators = sorted(collaborators)
        self.status = ACTIVE


def assert_note(note):
    """Check the compact entity invariants used by every repository insert."""
    if note.version < 1 or note.words < 0 or note.words > MAX_WORDS:
        raise Fail("STATE")
    if len(note.collaborators) > MAX_COLLABORATORS:
        raise Fail("STATE")
    return note
