"""Domain entities, status constants and invariant guards."""

ACTIVE = "ACTIVE"
ARCHIVED = "ARCHIVED"
STATUSES = (ACTIVE, ARCHIVED)
MAX_WORDS = 1000000


class Note:
    """An archivable notebook entry with a monotone revision counter."""

    __slots__ = ("nid", "book", "title", "words", "status", "tags", "rev")

    def __init__(self, nid, book, title, words, tags, status, rev):
        self.nid = nid
        self.book = book
        self.title = title
        self.words = words
        self.status = status
        self.tags = list(tags)
        self.rev = rev


def build(nid, book, title, words, tags):
    """Construct a fresh ACTIVE note at revision one."""
    return Note(nid, book, title, words, list(tags), ACTIVE, 1)


def clone(note):
    """Deep copy used by the snapshot journal."""
    return Note(note.nid, note.book, note.title, note.words,
                list(note.tags), note.status, note.rev)


def tag_text(note):
    """Render the tag set as a stable comma list, or '-' when empty."""
    return ",".join(note.tags) if note.tags else "-"


def note_line(note):
    """Canonical single-line rendering used by FILTER."""
    return "NOTE id=%s book=%s title=%s words=%d status=%s tags=%s rev=%d" % (
        note.nid, note.book, note.title, note.words,
        note.status, tag_text(note), note.rev)


def status_of(text):
    """Map a case-insensitive status token onto a domain constant."""
    if text is None:
        return None
    upper = text.upper()
    if upper not in STATUSES:
        return None
    return upper
