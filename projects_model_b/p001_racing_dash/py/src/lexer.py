"""Line lexer and strict scalar decoders for the Racing Dash protocol."""

import re

_INT_RE = re.compile(r"^[+-]?[0-9]+$")
_KEY_RE = re.compile(r"^[a-z_]{1,16}$")
_ID_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,11}$")
_NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")


def tokenize(line):
    """Split a protocol line into non-empty whitespace tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def decode_pairs(tokens):
    """Decode key=value tokens, rejecting duplicate or malformed pairs."""
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return None, "BAD_SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or not _KEY_RE.match(key.lower()):
            return None, "BAD_SYNTAX"
        key = key.lower()
        if key in args:
            return None, "DUPLICATE_ARG"
        args[key] = value
    return args, None


def decode_line(line):
    """Return command, argument dictionary, and optional error code."""
    tokens = tokenize(line)
    if not tokens:
        return None, {}, None
    command = tokens[0].upper()
    if not command.isalpha():
        return command, {}, "BAD_SYNTAX"
    args, error = decode_pairs(tokens)
    return command, args, error


def parse_int(value, low, high):
    """Parse one bounded decimal integer or return None."""
    if value is None or not _INT_RE.match(value):
        return None
    number = int(value, 10)
    if number < low or number > high:
        return None
    return number


def valid_id(value):
    """Validate and canonicalise a car identifier."""
    if value is None or not _ID_RE.match(value):
        return None
    return value.upper()


def valid_name(value, low=1, high=16):
    """Validate a track or display name without locale-sensitive rules."""
    if value is None or len(value) < low or len(value) > high:
        return None
    if not _NAME_RE.match(value):
        return None
    return value
