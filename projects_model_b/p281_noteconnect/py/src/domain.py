"""Notebook entities, graph invariants, and policy constants."""

from dataclasses import dataclass, field

MIN_SCORE = 0
MAX_SCORE = 100
ALERT_SCORE = 90
MAX_DEPTH = 8
MAX_TOP = 20


@dataclass
class Note:
    """A notebook note with an undirected adjacency set."""

    note_id: str
    title: str
    tag: str
    score: int
    links: set = field(default_factory=set)


class DomainError(Exception):
    """A domain-level failure with a protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def build_note(note_id, title, tag, score):
    """Construct a validated note entity."""
    if score < MIN_SCORE or score > MAX_SCORE:
        raise DomainError("BAD_ARG")
    return Note(note_id, title, tag, score)


def link_notes(notes, source, target):
    """Add a symmetric edge after enforcing endpoint invariants."""
    if source == target:
        raise DomainError("BAD_ARG")
    if source not in notes or target not in notes:
        raise DomainError("NOT_FOUND")
    if target in notes[source].links:
        raise DomainError("EXISTS")
    notes[source].links.add(target)
    notes[target].links.add(source)


def unlink_all(notes, note_id):
    """Detach a note id from every neighboring note."""
    if note_id in notes:
        for neighbor in list(notes[note_id].links):
            if neighbor in notes:
                notes[neighbor].links.discard(note_id)
        notes[note_id].links.clear()


def clone_notes(notes):
    """Create an independent snapshot of every note and edge."""
    return {
        note_id: Note(note.note_id, note.title, note.tag, note.score, set(note.links))
        for note_id, note in notes.items()
    }


def should_alert(score):
    """Apply the high-score notebook policy threshold."""
    return score >= ALERT_SCORE
