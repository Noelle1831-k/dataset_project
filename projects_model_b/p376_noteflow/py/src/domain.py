"""Domain entities, constants, and shared command errors."""

COLORS = ("amber", "blue", "green", "rose", "slate", "violet")
SORT_FIELDS = ("id", "title", "words", "priority", "score", "out", "in")
MAX_WORDS = 100000
MIN_PRIORITY = 1
MAX_PRIORITY = 5


class FlowError(Exception):
    """A deterministic protocol failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Note:
    """A mutable note entity; sequence numbers make updates observable."""

    def __init__(self, ident, title, color, priority, words, sequence):
        self.ident = ident
        self.title = title
        self.color = color
        self.priority = priority
        self.words = words
        self.sequence = sequence
        self.active = True

    def copy(self):
        """Return an independent entity copy for journal snapshots."""
        clone = Note(self.ident, self.title, self.color, self.priority,
                     self.words, self.sequence)
        clone.active = self.active
        return clone


def make_note(ident, title, color, priority, words, sequence):
    """Build a note after checking the domain invariants."""
    if color not in COLORS:
        raise FlowError("BAD_VALUE")
    if priority < MIN_PRIORITY or priority > MAX_PRIORITY:
        raise FlowError("BAD_VALUE")
    if words < 0 or words > MAX_WORDS:
        raise FlowError("BAD_VALUE")
    return Note(ident, title, color, priority, words, sequence)


def score_note(note, outgoing, incoming):
    """Compute the integer ranking score for an active note."""
    return note.words + 200 * note.priority + 25 * outgoing + 10 * incoming
