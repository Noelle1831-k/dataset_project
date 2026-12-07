"""BookTrack entities, status constants, builders, and invariant checks."""

from dataclasses import dataclass

STATUS_WANT = 0
STATUS_READING = 1
STATUS_READ = 2

STATUS_NAMES = {STATUS_WANT: "want", STATUS_READING: "reading", STATUS_READ: "read"}
STATUS_VALUES = {"want": STATUS_WANT, "reading": STATUS_READING, "read": STATUS_READ}
MAX_PAGES = 1_000_000


@dataclass(frozen=True)
class Profile:
    """A reader profile with a lifetime page goal."""
    user: str
    name: str
    goal: int


@dataclass(frozen=True)
class Entry:
    """One book on a reader's list."""
    user: str
    book: str
    title: str
    total: int
    pages: int
    status: int


def check_token(value, label, limit=31):
    """Validate a compact identifier token."""
    if not value or len(value) > limit:
        raise ValueError(f"invalid {label}")
    return value


def make_profile(user, name, goal):
    """Build a profile after applying all field bounds."""
    if len(user) > 31 or len(name) > 63:
        raise ValueError("token too long")
    if goal < 1 or goal > MAX_PAGES:
        raise ValueError("goal range")
    return Profile(user, name, goal)


def make_entry(user, book, title, total, pages, status):
    """Build a book entry and enforce progress invariants."""
    if len(user) > 31 or len(book) > 31 or len(title) > 63:
        raise ValueError("token too long")
    if total < 1 or total > MAX_PAGES or pages < 0 or pages > total:
        raise ValueError("page range")
    if status not in STATUS_NAMES:
        raise ValueError("status range")
    if status == STATUS_READ and pages != total:
        raise ValueError("read entry must be complete")
    if status == STATUS_WANT and pages != 0:
        raise ValueError("want entry must be empty")
    return Entry(user, book, title, total, pages, status)


def status_name(status):
    """Render a status constant as its canonical token."""
    return STATUS_NAMES[status]


def parse_status(text):
    """Decode a state token, rejecting unknown values with ERR STATE."""
    if text not in STATUS_VALUES:
        from lexer import ProtocolError
        raise ProtocolError("STATE")
    return STATUS_VALUES[text]


def entry_pct(entry):
    """Return floor percentage of this book completed."""
    return (entry.pages * 100) // entry.total
