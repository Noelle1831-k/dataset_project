"""Tokenization and strict primitive decoders for the TimeSync protocol."""

MAX_TOKENS = 32
ID_LEN = 16
TITLE_LEN = 24
INT32_MAX = 2147483647

ID_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")
TITLE_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.-")


def tokenize(line):
    """Split a protocol line on ASCII whitespace without decoding values."""
    return line.strip().split()


def parse_int(text):
    """Parse a signed decimal 32-bit integer, returning None on failure."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isascii() or not body.isdigit():
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    if value < -INT32_MAX - 1 or value > INT32_MAX:
        return None
    return value


def valid_id(text):
    """Return True when a task identifier has the permitted form."""
    return 0 < len(text) <= ID_LEN and all(ch in ID_CHARS for ch in text)


def canonical_id(text):
    """Uppercase a validated identifier, otherwise return None."""
    return text.upper() if valid_id(text) else None


def valid_title(text):
    """Return True when a title token has the permitted form."""
    return 0 < len(text) <= TITLE_LEN and all(ch in TITLE_CHARS for ch in text)


def split_kv(text):
    """Split one key=value field, rejecting missing or empty components."""
    if "=" not in text:
        return None
    key, value = text.split("=", 1)
    if not key or not value:
        return None
    return key.lower(), value
