"""Token decoding and syntactic validation for the pattern CLI."""
import re

_KEY_RE = re.compile(r"[a-z][a-z0-9_]*")
_ID_RE = re.compile(r"[a-z][a-z0-9_]{0,15}")
_INT_RE = re.compile(r"-?[0-9]+")


class LexError(Exception):
    """A recoverable protocol error with its canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line, returning the uppercase verb and raw tokens."""
    parts = line.split()
    if not parts:
        raise LexError("ERR_SYNTAX")
    return parts[0].upper(), parts[1:]


def parse_fields(tokens):
    """Decode key=value tokens and reject malformed or duplicate keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("ERR_SYNTAX")
        key, value = token.split("=", 1)
        if not _KEY_RE.fullmatch(key) or not value or key in fields:
            raise LexError("ERR_ARG")
        fields[key] = value
    return fields


def decode_int(text, low, high):
    """Decode a bounded base-10 integer with explicit range errors."""
    if not _INT_RE.fullmatch(text):
        raise LexError("ERR_ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("ERR_RANGE")
    return value


def decode_id(text):
    """Validate the compact lowercase identifier grammar."""
    if not _ID_RE.fullmatch(text):
        raise LexError("ERR_ID")
    return text


def decode_choice(text, choices):
    """Decode one token from a fixed domain vocabulary."""
    if text not in choices:
        raise LexError("ERR_ARG")
    return text


def require(fields, key):
    """Fetch a mandatory field or fail with the missing-argument code."""
    if key not in fields:
        raise LexError("ERR_ARG")
    return fields[key]


def reject_unknown(fields, allowed):
    """Reject keys outside a command's declared argument surface."""
    if any(key not in allowed for key in fields):
        raise LexError("ERR_ARG")
