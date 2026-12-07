"""Strict line tokenization and scalar decoders for the tracker protocol."""

import re

MAX_ID_LEN = 16
MAX_NAME_LEN = 24
_INT_RE = re.compile(r"^-?\d+$")
_IDENT_RE = re.compile(r"^[A-Za-z0-9_-]+$")


class ParsedLine:
    """A non-empty command line split into trimmed fields."""

    def __init__(self, raw):
        self.tokens = raw.strip().split()
        self.command = self.tokens[0].upper() if self.tokens else ""

    def count(self):
        return len(self.tokens)

    def arg(self, index):
        return self.tokens[index]

    def args(self):
        return self.tokens[1:]


def tokenize(raw):
    """Return a parsed line or None for whitespace-only input."""
    if not raw or not raw.strip():
        return None
    return ParsedLine(raw)


def parse_int(token):
    """Decode a strict base-10 integer, returning None on malformed input."""
    if token is None or len(token) > 12 or not _INT_RE.match(token):
        return None
    try:
        return int(token)
    except ValueError:
        return None


def bounded_int(token, low, high):
    """Decode an integer and enforce an inclusive numeric range."""
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def valid_identifier(token, max_len=MAX_NAME_LEN):
    """Accept compact alphanumeric identifiers used by names and ids."""
    return bool(token) and len(token) <= max_len and bool(_IDENT_RE.match(token))


def expect_args(parsed, count):
    """Return True only when the command has exactly count arguments."""
    return parsed is not None and parsed.count() == count + 1
