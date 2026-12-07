"""Predicate filtering, inclusive range scans and deterministic ranking."""

SORT_KEYS = ("id", "words", "title", "rev")
ORDERS = ("asc", "desc")
MAX_LIMIT = 500


class Query:
    """Filter criteria carrying deterministic defaults."""

    def __init__(self):
        self.book = None
        self.status = None
        self.tags = []
        self.min_words = 0
        self.max_words = 1000000
        self.sort = "id"
        self.order = "asc"
        self.limit = 50


def matches(note, query):
    """Evaluate the conjunction of every declared predicate."""
    if query.book is not None and note.book != query.book:
        return False
    if query.status is not None and note.status != query.status:
        return False
    if note.words < query.min_words or note.words > query.max_words:
        return False
    for tag in query.tags:
        if tag not in note.tags:
            return False
    return True


def scan(notes, query):
    """Apply the predicate set over a list of notes."""
    return [note for note in notes if matches(note, query)]


def _field(name):
    if name == "words":
        return lambda note: note.words
    if name == "title":
        return lambda note: note.title
    if name == "rev":
        return lambda note: note.rev
    return lambda note: note.nid


def order_notes(notes, sort_key, descending):
    """Stable two-pass sort: primary direction, id ascending as tie-break."""
    base = sorted(notes, key=lambda note: note.nid)
    if sort_key == "id":
        return sorted(base, key=lambda note: note.nid, reverse=descending)
    return sorted(base, key=_field(sort_key), reverse=descending)


def rank(notes, count):
    """Leaderboard: words descending, id ascending on ties."""
    ordered = sorted(notes, key=lambda note: note.nid)
    ordered = sorted(ordered, key=lambda note: note.words, reverse=True)
    return ordered[:count]
