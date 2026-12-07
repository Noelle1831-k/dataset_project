"""Observation entity, token invariants, and canonical value validation."""

from dataclasses import dataclass
from lexer import LineError, parse_int

MAX_ID = 1_000_000
MAX_VALUE = 1_000_000
MAX_TOKEN = 12
TOKEN_EXTRA = "_"


@dataclass(frozen=True)
class Observation:
    """An immutable numeric observation in a named group and category tag."""

    oid: int
    group: str
    value: int
    tag: str


def valid_token(text):
    """Return True only for a short non-empty portable identifier."""
    if not text or len(text) > MAX_TOKEN:
        return False
    for char in text:
        if not (char.isascii() and (char.isalnum() or char in TOKEN_EXTRA)):
            return False
    return True


def require_token(text, code):
    """Validate a group or tag token or raise its field-specific error."""
    if not valid_token(text):
        raise LineError(code)
    return text


def make_observation(id_text, group, value_text, tag):
    """Build a validated observation from protocol fields."""
    oid = parse_int(id_text, 1, MAX_ID, "BAD_ID")
    value = parse_int(value_text, 0, MAX_VALUE, "BAD_VALUE")
    return Observation(oid, require_token(group, "BAD_GROUP"), value, require_token(tag, "BAD_TAG"))


def row_line(record):
    """Render a row in the canonical field order."""
    return "ROW id=%d group=%s value=%d tag=%s" % (
        record.oid, record.group, record.value, record.tag
    )
