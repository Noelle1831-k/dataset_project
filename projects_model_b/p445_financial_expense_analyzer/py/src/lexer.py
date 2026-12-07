"""Line tokenization and strict primitive decoding for the expense engine."""

from dataclasses import dataclass


@dataclass(frozen=True)
class Token:
    """A raw command token with its zero-based position."""
    text: str
    index: int


def tokenize(line):
    """Split a physical input line on ASCII whitespace."""
    return [Token(part, i) for i, part in enumerate(line.strip().split())]


def decode_int(token, low, high, error_code):
    """Decode a base-10 integer inside inclusive bounds."""
    text = token.text
    if not text or (text[0] == "-" and len(text) == 1):
        return None, "ERR BAD_AMOUNT"
    digits = text[1:] if text[0] == "-" else text
    if not digits.isdigit() or not digits.isascii():
        return None, "ERR BAD_AMOUNT"
    value = int(text)
    if value < low or value > high:
        return None, error_code
    return value, None


def decode_positive(token, high, error_code):
    """Decode a non-negative integer used by amounts and limits."""
    return decode_int(token, 0, high, error_code)


def is_valid_id(text):
    """Check the canonical expense identifier grammar."""
    if not 1 <= len(text) <= 16:
        return False
    return all(ch.isascii() and (ch.isalnum() or ch in "_-") for ch in text)


def is_valid_category(text):
    """Check the lowercase category grammar."""
    if not 1 <= len(text) <= 16:
        return False
    if not ("a" <= text[0] <= "z"):
        return False
    return all(("a" <= ch <= "z") or ch.isdigit() or ch in "_-" for ch in text)


def decode_id(token):
    """Validate and return an id token."""
    if not is_valid_id(token.text):
        return None, "ERR BAD_ID"
    return token.text, None


def decode_category(token):
    """Validate and return a normalized category token."""
    if not is_valid_category(token.text):
        return None, "ERR BAD_CATEGORY"
    return token.text, None
