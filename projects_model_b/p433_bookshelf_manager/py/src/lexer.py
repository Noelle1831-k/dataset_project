"""Token decoding and primitive validation for the bookshelf protocol."""

import re

INT_RE = re.compile(r"^-?[0-9]+$")
WORD_RE = re.compile(r"^[A-Za-z0-9._-]+$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")


def tokenize(line):
    """Split one input line into whitespace-delimited tokens."""
    if line is None:
        return []
    return line.strip().split()


def parse_kv(tokens, allowed=None):
    """Decode key=value tokens, rejecting duplicates and unknown keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or KEY_RE.match(key) is None:
            return None, "ERR SYNTAX"
        if allowed is not None and key not in allowed:
            return None, "ERR ARG"
        if key in fields:
            return None, "ERR SYNTAX"
        fields[key] = value
    return fields, None


def parse_int(value, low, high, label="value"):
    """Parse a strict decimal integer inside an inclusive interval."""
    if not isinstance(value, str) or INT_RE.match(value) is None:
        return None, "ERR ARG"
    try:
        number = int(value, 10)
    except ValueError:
        return None, "ERR ARG"
    if number < low or number > high:
        return None, "ERR RANGE"
    return number, None


def valid_word(value, limit, label="token"):
    """Validate a compact ASCII identifier or descriptive word token."""
    if not isinstance(value, str) or not value or len(value) > limit:
        return "ERR ARG"
    if WORD_RE.match(value) is None:
        return "ERR ARG"
    return None


def parse_limit(fields, default=100):
    """Decode an optional positive result limit."""
    if "limit" not in fields:
        return default, None
    return parse_int(fields["limit"], 1, 100, "limit")


def require_fields(fields, required):
    """Check that every required field exists and no field is extra."""
    if fields is None:
        return "ERR SYNTAX"
    if not required.issubset(fields.keys()):
        return "ERR ARG"
    return None
