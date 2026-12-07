"""Line tokenizer and typed argument validation helpers."""
import re

MAX_FIELDS = 20
INT_RE = re.compile(r"[+-]?[0-9]+")
ID_RE = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,23}")


def split_line(line):
    """Split a physical line into command and field tokens."""
    parts = line.strip().split()
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]


def parse_fields(tokens):
    """Decode key=value tokens, rejecting duplicates and malformed tokens."""
    fields = {}
    if len(tokens) > MAX_FIELDS:
        return None, "ERR SYNTAX too_many_fields"
    for token in tokens:
        if "=" not in token:
            return None, "ERR SYNTAX token=" + token
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            return None, "ERR SYNTAX token=" + token
        if key in fields:
            return None, "ERR ARG duplicate=" + key
        fields[key] = value
    return fields, None


def check_allowed(fields, allowed):
    """Reject unknown field names in their input order."""
    for key in fields:
        if key not in allowed:
            return "ERR ARG key=" + key
    return None


def require_fields(fields, required):
    """Return the first missing required key in canonical order."""
    for key in required:
        if key not in fields:
            return "ERR ARG key=" + key
    return None


def parse_int(value, key, low, high):
    """Strictly decode a bounded signed integer field."""
    if not INT_RE.fullmatch(value):
        return None, "ERR TYPE key=" + key
    try:
        number = int(value, 10)
    except ValueError:
        return None, "ERR TYPE key=" + key
    if number < low or number > high:
        return None, "ERR RANGE key=" + key
    return number, None


def parse_id(value):
    """Validate the canonical short trip identifier."""
    if not ID_RE.fullmatch(value):
        return None, "ERR ARG key=id"
    return value, None


def parse_enum(value, allowed, key):
    """Decode one member of a canonical lowercase enum set."""
    lowered = value.lower()
    if lowered not in allowed:
        return None, "ERR TYPE key=" + key
    return lowered, None
