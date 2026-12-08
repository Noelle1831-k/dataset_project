"""Whitespace tokenizer and strict typed token decoders."""

MAX_TOKENS = 12
MAX_TOKEN_LENGTH = 32
DIGITS = "0123456789"
ID_EXTRA = "_"


def uppercase(text):
    """Return the canonical upper-case form of a token."""
    return text.upper()


def tokenize(line):
    """Split one protocol line, returning None when lexically oversized."""
    parts = line.strip().split()
    if not parts:
        return []
    if len(parts) > MAX_TOKENS:
        return None
    for part in parts:
        if len(part) > MAX_TOKEN_LENGTH:
            return None
    return parts


def parse_int(text, low, high):
    """Decode an unsigned decimal integer inside an inclusive range."""
    if not text:
        return None
    for char in text:
        if char not in DIGITS:
            return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    """Decode a bounded ASCII identifier and return its canonical spelling."""
    if not text or len(text) > 16:
        return None
    for char in text:
        if not (char in DIGITS or char == ID_EXTRA or "A" <= char.upper() <= "Z"):
            return None
    return text.upper()


def parse_choice(text, allowed):
    """Decode one of a fixed set of upper-case domain words."""
    value = text.upper()
    if value not in allowed:
        return None
    return value
