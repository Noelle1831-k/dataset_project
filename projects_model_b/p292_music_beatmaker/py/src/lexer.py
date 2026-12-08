"""Line tokenizer and typed field decoder for the beatmaker protocol."""

from dataclasses import dataclass


class InputError(Exception):
    """A recoverable protocol error carrying a stable error code."""

    def __init__(self, code, detail="bad input"):
        super().__init__(detail)
        self.code = code
        self.detail = detail


@dataclass(frozen=True)
class Request:
    """A canonical verb plus validated key=value fields."""

    verb: str
    fields: dict


ALLOWED_VERBS = (
    "DEFINE", "PLACE", "REMOVE", "CONFIG", "FILTER", "ROLLBACK", "REPORT",
    "EXIT", "QUIT",
)


def tokenize(raw):
    """Split a line into whitespace-delimited tokens."""
    stripped = raw.strip()
    if not stripped:
        return []
    return stripped.split()


def decode_fields(tokens):
    """Decode every token as a non-empty key=value pair."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise InputError("SYNTAX", "expected key=value")
        key, value = token.split("=", 1)
        if not key or not value:
            raise InputError("SYNTAX", "empty key or value")
        if key in fields:
            raise InputError("DUP_KEY", "duplicate field")
        fields[key] = value
    return fields


def as_int(fields, key, low, high, required=True):
    """Read a bounded base-10 integer, rejecting signs and junk."""
    if key not in fields:
        if required:
            raise InputError("MISSING", "missing " + key)
        return None
    text = fields[key]
    if not text.isdigit():
        raise InputError("BAD_INT", "invalid integer " + key)
    value = int(text)
    if value < low or value > high:
        raise InputError("RANGE", "out of range " + key)
    return value


def as_word(fields, key, required=True):
    """Read an alphanumeric identifier of at most 48 characters."""
    if key not in fields:
        if required:
            raise InputError("MISSING", "missing " + key)
        return None
    text = fields[key]
    if len(text) > 48 or not text.isalnum():
        raise InputError("BAD_ID", "invalid identifier")
    return text


def as_choice(fields, key, choices, default=None):
    """Read one of a fixed set of lowercase choices."""
    if key not in fields:
        if default is not None:
            return default
        raise InputError("MISSING", "missing " + key)
    value = fields[key]
    if value not in choices:
        raise InputError("BAD_CHOICE", "invalid " + key)
    return value


def parse_line(raw):
    """Tokenize and decode a line into a Request, or return None if blank."""
    tokens = tokenize(raw)
    if not tokens:
        return None
    verb = tokens[0].upper()
    if verb not in ALLOWED_VERBS:
        raise InputError("BAD_VERB", "unknown command")
    fields = decode_fields(tokens[1:])
    return Request(verb, fields)
