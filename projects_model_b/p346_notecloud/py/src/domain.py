"""Domain entities, canonical tags and text invariants for NoteCloud."""
import re

from lexer import ProtocolError

VISIBILITIES = ("private", "shared")
SORT_KEYS = ("words", "title", "id")
WORDS_MAX = 100000
TAGS_LIMIT = 6
NAME_MAX = 40
NAME_RE = re.compile(r"^[a-z0-9_-]{1,40}$")
TITLE_RE = re.compile(r"^[A-Za-z0-9_-]{1,40}$")
TAG_RE = re.compile(r"^[a-z0-9_-]{1,12}$")


class Notebook:
    """A named notebook container owned by one visibility mode."""

    def __init__(self, nb_id, name, visibility):
        self.id = nb_id
        self.name = name
        self.visibility = visibility
        self.notes = []

    def summary(self):
        return "OK NB %d %s %s" % (self.id, self.name, self.visibility)


class Note:
    """A single note with a canonical tag set and a revision counter."""

    def __init__(self, note_id, nb_id, title, tags, words, pinned, rev=1):
        self.id = note_id
        self.nb = nb_id
        self.title = title
        self.tags = list(tags)
        self.words = words
        self.pinned = pinned
        self.rev = rev

    def copy(self):
        return Note(self.id, self.nb, self.title, self.tags, self.words,
                    self.pinned, self.rev)

    def has_tag(self, tag):
        return tag in self.tags

    def canonical(self):
        return format_tags(self.tags)

    def row(self):
        return "N %d %s %s %d %d" % (self.id, self.title, self.canonical(),
                                     self.words, self.pinned)

    def detail(self):
        return "title=%s tags=%s words=%d pinned=%d" % (
            self.title, self.canonical(), self.words, self.pinned)


def check_name(value):
    """Validate a notebook name and return it."""
    if NAME_RE.match(value) is None:
        raise ProtocolError("VALUE")
    return value


def check_title(value):
    """Validate a note title and return it."""
    if TITLE_RE.match(value) is None:
        raise ProtocolError("VALUE")
    return value


def check_visibility(value):
    """Validate a notebook visibility mode."""
    if value not in VISIBILITIES:
        raise ProtocolError("VALUE")
    return value


def parse_tags(raw):
    """Split, validate, deduplicate and sort a comma separated tag list."""
    if raw == "-":
        return []
    parts = raw.split(",")
    if len(parts) > TAGS_LIMIT:
        raise ProtocolError("ARGS")
    unique = {}
    for part in parts:
        if TAG_RE.match(part) is None:
            raise ProtocolError("VALUE")
        unique[part] = True
    return sorted(unique.keys())


def format_tags(tags):
    """Render a tag set as canonical output text."""
    if not tags:
        return "-"
    return ",".join(tags)


def check_words(value):
    """Validate the word count range."""
    if value < 0 or value > WORDS_MAX:
        raise ProtocolError("VALUE")
    return value


def check_pinned(value):
    """Validate the pinned flag range."""
    if value not in (0, 1):
        raise ProtocolError("VALUE")
    return value


def lower_median(values):
    """Return the lower median of an already sorted integer list."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]
