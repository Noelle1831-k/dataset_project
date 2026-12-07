"""Tokenizer and scalar decoders shared by the document engine."""

MIN_WORDS = 0
MAX_WORDS = 100000
MIN_TABLES = 0
MAX_TABLES = 1000
MIN_IMAGES = 0
MAX_IMAGES = 1000
MAX_ID_LEN = 24
DIGITS = "0123456789"
ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"


class LexError(ValueError):
    """Raised when a line cannot be decoded into typed arguments."""


def split_line(line):
    """Split a raw line on single spaces and drop empty fragments."""
    return [token for token in line.strip().split(" ") if token]


def parse_pairs(tokens, allowed):
    """Decode `key=value` tokens into a dict, rejecting unknown keys."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("syntax")
        key, value = token.split("=")
        if not key or not value:
            raise LexError("syntax")
        if key not in allowed:
            raise LexError("syntax")
        if key in pairs:
            raise LexError("syntax")
        pairs[key] = value
    return pairs


def is_digits(raw):
    """ASCII-only digit check so every language agrees on numerics."""
    if not raw:
        return False
    for ch in raw:
        if ch not in DIGITS:
            return False
    return True


def parse_int(raw, low, high):
    """Parse a bounded non-negative integer or raise LexError."""
    if not is_digits(raw):
        raise LexError("bad")
    value = int(raw)
    if value < low or value > high:
        raise LexError("bad")
    return value


def parse_id(raw):
    """Validate and return a document identifier."""
    if not raw or len(raw) > MAX_ID_LEN:
        raise LexError("bad")
    for ch in raw:
        if ch not in ID_CHARS:
            raise LexError("bad")
    return raw


def require(pairs, key):
    """Fetch a mandatory argument or raise a syntax error."""
    if key not in pairs:
        raise LexError("syntax")
    return pairs[key]
