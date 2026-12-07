"""Line tokenizer plus strict integer and key=value decoders."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_]+$")
INT_RE = re.compile(r"^-[0-9]+$|^[0-9]+$")


class LexError(Exception):
    """Carries the public error code for a rejected token."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code
        self.detail = detail


def tokenize(line):
    """Split a non-blank protocol line on ASCII whitespace."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(raw, low, high):
    """Decode a base-10 integer, rejecting signs and values outside bounds."""
    if not isinstance(raw, str) or not INT_RE.match(raw):
        raise LexError("ARG", "integer expected")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG", "integer outside bounds")
    return value


def parse_id(raw):
    """Validate and return an entity identifier."""
    if not isinstance(raw, str) or len(raw) > 32 or not ID_RE.match(raw):
        raise LexError("ARG", "invalid identifier")
    return raw


def parse_pairs(tokens):
    """Turn tokens into a duplicate-free string dictionary."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX", "assignment expected")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX", "empty assignment side")
        if key in pairs:
            raise LexError("ARG", "duplicate key")
        pairs[key] = value
    return pairs


def select_keys(pairs, allowed, required):
    """Require named keys and reject every key outside the allowed set."""
    for key in required:
        if key not in pairs:
            raise LexError("ARG", "missing " + key)
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG", "unknown " + key)
    return pairs


def scalar(pairs, key, low, high, fallback=None):
    """Read an optional bounded integer from a parsed pair map."""
    if key not in pairs:
        if fallback is None:
            raise LexError("ARG", "missing " + key)
        return fallback
    return parse_int(pairs[key], low, high)


def literal(pairs, key, choices, fallback=None):
    """Read a constrained word such as a sort key or direction flag."""
    if key not in pairs:
        if fallback is None:
            raise LexError("ARG", "missing " + key)
        return fallback
    value = pairs[key]
    if value not in choices:
        raise LexError("ARG", "bad " + key)
    return value
