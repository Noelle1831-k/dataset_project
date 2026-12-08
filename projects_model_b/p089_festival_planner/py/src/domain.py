"""Festival entities, status vocabulary, and invariant helpers."""
from dataclasses import dataclass

GENRES = ("rock", "pop", "jazz", "electronic", "folk", "hiphop")
GENRE_SET = frozenset(GENRES)
STATUSES = ("active", "inactive")
TOKEN_RE = __import__("re").compile(r"[A-Za-z0-9_-]{1,20}$")
MAX_ARTISTS = 128


class DomainError(Exception):
    """Domain-level failure carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Artist:
    """A booked performer and the recurring economics attached to it."""

    artist_id: str
    name: str
    genre: str
    fee: int
    draw: int
    status: str = "active"

    def clone(self):
        return Artist(self.artist_id, self.name, self.genre, self.fee, self.draw, self.status)


def valid_token(value):
    """Return true for a compact identifier accepted by the protocol."""
    return bool(TOKEN_RE.fullmatch(value))


def parse_genre(value):
    """Canonicalize a genre token or raise ARG."""
    genre = value.lower()
    if genre not in GENRE_SET:
        raise DomainError("ARG")
    return genre


def parse_status(value):
    """Canonicalize an artist status or raise ARG."""
    status = value.lower()
    if status not in STATUSES:
        raise DomainError("ARG")
    return status


def build_artist(artist_id, name, genre, fee, draw):
    """Validate every constructor invariant before creating an Artist."""
    if not valid_token(artist_id) or not valid_token(name):
        raise DomainError("ARG")
    if fee < 0 or draw < 0:
        raise DomainError("ARG")
    return Artist(artist_id, name, parse_genre(genre), fee, draw)


def clamp(value, low, high):
    """Bound an integer into the inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def artist_score(artist):
    """Integer efficiency score; a zero fee is legal and safe."""
    return (artist.draw * 1000) // (artist.fee + 1)
