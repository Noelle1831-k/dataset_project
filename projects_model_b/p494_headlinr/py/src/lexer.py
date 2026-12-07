"""Line tokenizer plus primitive protocol validators."""
import re

SLUG_RE = re.compile(r"[a-z0-9][a-z0-9_-]{0,23}")


def is_slug(value):
    """Return true for a canonical lower-case identifier."""
    return bool(SLUG_RE.fullmatch(value))


def parse_int(value, low, high):
    """Parse a bounded non-negative decimal integer or return None."""
    if not value or not value.isdigit():
        return None
    number = int(value)
    if number < low or number > high:
        return None
    return number


def split_fields(parts):
    """Decode unique key=value tokens into a dictionary."""
    fields = {}
    for token in parts:
        if token.count("=") != 1:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None
        fields[key] = value
    return fields


def parse_line(line):
    """Split one protocol line into command and fields."""
    parts = line.split()
    if not parts:
        return None, None, None
    command = parts[0].upper()
    fields = split_fields(parts[1:])
    if fields is None:
        return command, None, "SYNTAX"
    return command, fields, None
