"""Concept entities, field constants, validation, and the integer score model."""
import re
from dataclasses import dataclass

FIELDS = ("PHYSICS", "CHEMISTRY", "BIOLOGY", "ASTRONOMY", "ECOLOGY", "NEUROSCIENCE")
FIELD_SET = set(FIELDS)
SORTS = ("score", "id", "depth", "difficulty")
DIFFICULTY_MIN, DIFFICULTY_MAX = 1, 100
DEPTH_MIN, DEPTH_MAX = 1, 8
_ID_PATTERN = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,15}")
_TITLE_PATTERN = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,31}")


class DomainError(Exception):
    """A validation failure with a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Concept:
    """An immutable visualization concept record."""

    concept_id: str
    field_name: str
    difficulty: int
    depth: int
    title: str
    seq: int

    @property
    def score(self):
        """Return the deterministic integer visualization score."""
        return 150 + self.depth * 30 + (100 - self.difficulty) * 2


def normalize_id(raw):
    """Validate and canonicalize a concept identifier."""
    if not isinstance(raw, str) or not _ID_PATTERN.fullmatch(raw):
        raise DomainError("BAD_ARG")
    return raw.upper()


def normalize_title(raw):
    """Validate a title token while preserving its original spelling."""
    if not isinstance(raw, str) or not _TITLE_PATTERN.fullmatch(raw):
        raise DomainError("BAD_ARG")
    return raw


def normalize_field(raw):
    """Validate a field name and return its canonical uppercase form."""
    if not isinstance(raw, str):
        raise DomainError("FIELD")
    field = raw.upper()
    if field not in FIELD_SET:
        raise DomainError("FIELD")
    return field


def decode_difficulty(raw):
    """Decode an integer difficulty in the inclusive 1..100 range."""
    try:
        value = int(raw, 10)
    except (TypeError, ValueError):
        raise DomainError("BAD_ARG")
    if str(value) != raw.strip() or not 1 <= value <= 100:
        raise DomainError("BAD_ARG")
    return value


def decode_depth(raw):
    """Decode an integer depth in the inclusive 1..8 range."""
    try:
        value = int(raw, 10)
    except (TypeError, ValueError):
        raise DomainError("BAD_ARG")
    if str(value) != raw.strip() or not 1 <= value <= 8:
        raise DomainError("BAD_ARG")
    return value


def make_concept(raw_id, raw_field, raw_difficulty, raw_depth, raw_title, seq):
    """Build a validated concept from primitive protocol values."""
    return Concept(
        normalize_id(raw_id),
        normalize_field(raw_field),
        decode_difficulty(raw_difficulty),
        decode_depth(raw_depth),
        normalize_title(raw_title),
        seq,
    )


def with_updates(concept, pairs):
    """Return a new concept after applying validated update pairs."""
    if not pairs:
        raise DomainError("ARGS")
    field = concept.field_name
    difficulty = concept.difficulty
    depth = concept.depth
    title = concept.title
    if "field" in pairs:
        field = normalize_field(pairs["field"])
    if "difficulty" in pairs:
        difficulty = decode_difficulty(pairs["difficulty"])
    if "depth" in pairs:
        depth = decode_depth(pairs["depth"])
    if "title" in pairs:
        title = normalize_title(pairs["title"])
    return Concept(concept.concept_id, field, difficulty, depth, title, concept.seq)
