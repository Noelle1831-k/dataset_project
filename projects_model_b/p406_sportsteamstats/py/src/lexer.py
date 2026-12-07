"""Line tokenization and strict field decoding for the CLI."""

import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_.-]{1,24}$")


class LexError(Exception):
    """A user-facing lexical or argument error."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_command(raw):
    """Return an uppercase command and its argument tokens."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def parse_pairs(tokens):
    """Decode unique lower-case key=value tokens."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(text, low=None, high=None):
    """Parse a base-10 integer with explicit inclusive bounds."""
    if not text or any(ch not in "-0123456789" for ch in text):
        raise LexError("BAD_TYPE")
    if text == "-" or text.count("-") > 1 or "-" in text[1:]:
        raise LexError("BAD_TYPE")
    value = int(text, 10)
    if (low is not None and value < low) or (high is not None and value > high):
        raise LexError("RANGE")
    return value


def validate_keys(pairs, required, optional=()):
    """Reject missing and unknown keys, returning nothing on success."""
    allowed = set(required) | set(optional)
    for key in required:
        if key not in pairs:
            raise LexError("ARG")
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG")


def parse_id_text(value):
    """Validate a team identifier token."""
    if not ID_RE.match(value):
        raise LexError("ARG")
    return value


def parse_name_text(value):
    """Validate a display-name token."""
    if not NAME_RE.match(value):
        raise LexError("ARG")
    return value
