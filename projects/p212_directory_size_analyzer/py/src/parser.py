"""Strict tokenizer and scalar validators shared by the CLI engine."""

MAX_BYTES = 1000000000000
MAX_DIRS = 512
MAX_HISTORY = 64
MAX_DEPTH = 32
MAX_NAME = 32
MAX_OWNER = 24
MAX_ID = 1000000000

WORD_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-"


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.split()


def is_canonical_uint(text):
    """True when text is a canonically written decimal integer (no signs)."""
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    if len(text) > 1 and text[0] == "0":
        return False
    return True


def parse_uint(text, limit):
    """Parse a bounded non-negative integer, returning None on any defect."""
    if not is_canonical_uint(text):
        return None
    value = int(text)
    if value > limit:
        return None
    return value


def parse_id(text):
    """Directory identifiers start at one; zero and garbage are rejected."""
    value = parse_uint(text, MAX_ID)
    if value is None or value < 1:
        return None
    return value


def valid_word(text, limit):
    """Validate a name/owner token against the allowed character alphabet."""
    size = len(text)
    if size < 1 or size > limit:
        return False
    index = 0
    while index < size:
        ch = text[index]
        if ch not in WORD_CHARS:
            return False
        index += 1
    return True


def parse_owner(text):
    """Owner tokens accept the same alphabet as directory names."""
    if not valid_word(text, MAX_OWNER):
        return None
    return text


def parse_bounds(lo_text, hi_text):
    """Parse an inclusive numeric window used by QUERY."""
    low = parse_uint(lo_text, MAX_BYTES)
    high = parse_uint(hi_text, MAX_BYTES)
    if low is None or high is None:
        return None
    if low > high:
        return None
    return (low, high)
