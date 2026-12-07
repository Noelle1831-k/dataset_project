"""Token and integer decoding primitives for the line protocol."""
import re

WORD_RE = re.compile(r"[A-Za-z0-9_-]+$")
INT_RE = re.compile(r"[+-]?[0-9]+$")


class LexError(Exception):
    """A recoverable protocol error carrying its canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split a physical line into bounded whitespace tokens."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    if len(parts) > 12:
        raise LexError("ARG")
    return parts


def parse_pairs(tokens):
    """Decode key=value tokens, rejecting duplicates and malformed pairs."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return pairs


def word(raw, low=1, high=24):
    """Validate an ASCII word token and its length bounds."""
    if not WORD_RE.fullmatch(raw) or len(raw) < low or len(raw) > high:
        raise LexError("ARG")
    return raw


def parse_int(raw, low, high):
    """Strictly decode a base-10 integer and enforce inclusive bounds."""
    if not INT_RE.fullmatch(raw):
        raise LexError("TYPE")
    value = int(raw)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def check_keys(pairs, required, optional=()):
    """Require every mandatory key while rejecting unknown or extra keys."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in pairs):
        raise LexError("ARG")
    if any(key not in pairs for key in required):
        raise LexError("ARG")
    return pairs
