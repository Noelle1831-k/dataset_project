"""Line tokenization and typed field decoding for the quest CLI."""
import re

ID_RE = re.compile(r"[A-Za-z0-9_-]{1,16}")
KEY_RE = re.compile(r"[a-z][a-z0-9_]*")
INT_RE = re.compile(r"[+-]?[0-9]+")


class LexError(Exception):
    """An input error carrying a canonical protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a trimmed non-empty line into whitespace-delimited tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_fields(tokens):
    """Decode key=value tokens, rejecting duplicates and malformed pairs."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_RE.fullmatch(key) or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return fields


def parse_int(raw, low, high):
    """Decode a bounded base-10 integer or raise a BAD_ARG error."""
    if not INT_RE.fullmatch(raw):
        raise LexError("BAD_ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def parse_id(raw):
    """Return a valid quest identifier or reject it."""
    if not ID_RE.fullmatch(raw):
        raise LexError("BAD_ARG")
    return raw


def integer_field(fields, key, low, high, default):
    """Read an optional integer field while distinguishing missing values."""
    if key not in fields:
        return default
    return parse_int(fields[key], low, high)


def require_keys(fields, allowed):
    """Reject any field key outside a command's declared vocabulary."""
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")


def parse_line(line):
    """Parse a line into an uppercase command and a field dictionary."""
    tokens = tokenize(line)
    if not tokens:
        return None
    return tokens[0], parse_fields(tokens[1:])
