"""Line tokenization and strict scalar decoding for the coaching CLI."""

import re

_ID_RE = re.compile(r"[A-Za-z][A-Za-z0-9_]{0,11}\Z")
_INT_RE = re.compile(r"(?:-[0-9]+|[0-9]+)\Z")


def tokenize(line):
    """Split a command line on ASCII whitespace."""
    return line.strip().split()


def parse_keyvals(tokens):
    """Decode tokens after the command into a unique key/value mapping."""
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None
        fields[key] = value
    return fields


def decode_int(text, low, high):
    """Return a bounded integer, or None for malformed or out-of-range text."""
    if text is None or _INT_RE.fullmatch(text) is None:
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_identifier(text):
    """Accept short ASCII identifiers used by player records."""
    return text is not None and _ID_RE.fullmatch(text) is not None


def keys_are(fields, required, optional=()):
    """Check exact required/optional key membership."""
    if fields is None:
        return False
    names = set(fields)
    return set(required) <= names and names <= set(required) | set(optional)
