"""Line tokenizer and scalar decoders for the TaskOrganizer protocol."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
INT_RE = re.compile(r"^[+-]?[0-9]+$")


class LexError(Exception):
    """Raised when a command line cannot be tokenized."""


def tokenize(line):
    """Split a line into (upper command, ordered key/value pairs)."""
    parts = line.strip().split()
    if not parts:
        raise LexError("empty")
    cmd = parts[0].upper()
    pairs = []
    seen = set()
    for raw in parts[1:]:
        if raw.count("=") != 1:
            raise LexError("assignment")
        key, value = raw.split("=", 1)
        if not key or not value or key in seen:
            raise LexError("assignment")
        seen.add(key)
        pairs.append((key, value))
    return cmd, pairs


def as_int(value, lo, hi):
    """Decode an integer and enforce an inclusive range."""
    if not INT_RE.match(value):
        raise LexError("integer")
    number = int(value)
    if number < lo or number > hi:
        raise LexError("range")
    return number


def as_id(value):
    """Decode and validate a task identifier."""
    if not ID_RE.match(value):
        raise LexError("id")
    return value


def ensure_keys(pairs, allowed, required=()):
    """Reject unknown keys and missing required keys."""
    keys = {key for key, _ in pairs}
    unknown = keys - set(allowed)
    if unknown or not set(required).issubset(keys):
        raise LexError("keys")
    return dict(pairs)
