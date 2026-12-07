"""Tokenization, strict integer decoding, and shared numeric helpers."""

MAX_VALUE = 1_000_000_000
MIN_VALUE = -1_000_000_000
MAX_STEPS = 10_000
_ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split one protocol line into canonical tokens."""
    return line.strip().split()


def parse_int(text):
    """Decode a strict decimal integer, rejecting overflow and odd syntax."""
    if not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or len(body) > 10 or any(ch < "0" or ch > "9" for ch in body):
        return None
    value = int(text)
    if value < MIN_VALUE or value > MAX_VALUE:
        return None
    return value


def parse_steps(text):
    """Decode a rollback count without permitting signs or extras."""
    if not text or len(text) > 5 or any(ch < "0" or ch > "9" for ch in text):
        return None
    value = int(text)
    if value < 1 or value > MAX_STEPS:
        return None
    return value


def valid_id(text, limit=16):
    """Validate a compact dataset/key identifier."""
    return 1 <= len(text) <= limit and all(ch in _ID_CHARS for ch in text)


def valid_name(text, limit=32):
    """Validate a dataset display name."""
    return 1 <= len(text) <= limit and all(ch in _ID_CHARS for ch in text)


def trunc_div(numerator, denominator):
    """Integer division truncated toward zero for a positive denominator."""
    if denominator <= 0:
        return 0
    if numerator < 0:
        return -((-numerator) // denominator)
    return numerator // denominator


def render_err(code):
    """Return a stable protocol error line."""
    return "ERR " + code
