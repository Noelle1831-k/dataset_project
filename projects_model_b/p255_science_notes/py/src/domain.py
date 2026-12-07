"""Domain entities, constants, builders, and integer scoring rules."""
from dataclasses import dataclass, field

KINDS = ("text", "image", "diagram")
SORTS = ("nid_asc", "words_asc", "words_desc", "score_desc")
BONUS = {"text": 5, "image": 3, "diagram": 1}
MAX_WORDS = 250000
MAX_TAGS = 4


class DomainFault(Exception):
    """A semantic validation failure with a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Book:
    book: str
    subject: str
    title: str


@dataclass
class Note:
    nid: str
    book: str
    kind: str
    words: int
    tags: list = field(default_factory=list)
    bookmark: int = 0
    highlight: int = 0


def make_book(book, subject, title):
    """Build a validated notebook entity."""
    if not all(is_word(x, 24) for x in (subject, title)):
        raise DomainFault("BAD_ARG")
    if not is_word(book, 16):
        raise DomainFault("BAD_ARG")
    return Book(book, subject, title)


def make_note(nid, book, kind, words, tags, bookmark, highlight):
    """Build and validate a note; scoring is derived, never stored."""
    if not is_word(nid, 16) or kind not in KINDS:
        raise DomainFault("BAD_ARG")
    if words < 0 or words > MAX_WORDS or bookmark not in (0, 1):
        raise DomainFault("BAD_ARG")
    if highlight not in (0, 1) or len(tags) > MAX_TAGS:
        raise DomainFault("BAD_ARG")
    return Note(nid, book, kind, words, list(tags), bookmark, highlight)


def is_word(value, limit):
    """True for a clean ASCII domain token of bounded length."""
    if len(value) > limit or not value or not value[0].isascii() or not value[0].isalpha():
        return False
    return all(c.isascii() and (c.isalnum() or c in "_-") for c in value)


def parse_tags(raw):
    """Decode comma-separated tags; a lone dash means no tags."""
    if raw == "-":
        return []
    values = raw.split(",")
    if len(values) > MAX_TAGS:
        raise DomainFault("BAD_ARG")
    seen = set()
    for value in values:
        if not is_word(value, 12) or value in seen:
            raise DomainFault("BAD_ARG")
        seen.add(value)
    return values


def note_score(note):
    """Exact integer relevance score."""
    return note.words * 10 + note.bookmark * 40 + note.highlight * 25 + BONUS[note.kind]


def format_tags(tags):
    """Canonical compact tag rendering."""
    return ",".join(tags) if tags else "-"
