"""Phrasebook entities and the invariants that keep them well formed."""
from dataclasses import dataclass, field


@dataclass
class Phrase:
    """One practice phrase with drill counters."""
    pid: int
    text: str
    category: str
    level: int
    attempts: int = 0
    correct: int = 0


@dataclass
class Book:
    """A learner's phrasebook and its ordered phrase collection."""
    book_id: str
    level: int
    goal: str
    phrases: list = field(default_factory=list)
    next_pid: int = 1


def clone_book(book):
    """Copy a book deeply so journal snapshots cannot alias live state."""
    phrases = [Phrase(p.pid, p.text, p.category, p.level, p.attempts, p.correct)
               for p in book.phrases]
    return Book(book.book_id, book.level, book.goal, phrases, book.next_pid)


def make_book(book_id, level, goal):
    """Build a fresh book after command-level validation."""
    return Book(book_id, level, goal, [], 1)


def find_phrase(book, pid):
    """Return a phrase by id or None."""
    for phrase in book.phrases:
        if phrase.pid == pid:
            return phrase
    return None
