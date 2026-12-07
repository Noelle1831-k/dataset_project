"""Tokenizing and strict scalar parsing for the City Mapper CLI."""

MODES = ("WALK", "BIKE", "BUS", "RAIL")
MAX_VALUE = 1000000000
MAX_STOP_LEN = 15


def tokenize(line):
    """Split one raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_digits(text):
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_uint(text):
    """Parse a bounded non-negative decimal integer, or None on failure."""
    if not is_digits(text):
        return None
    value = int(text)
    if value > MAX_VALUE:
        return None
    return value


def parse_mode(text):
    for code in range(len(MODES)):
        if text == MODES[code]:
            return code
    return None


def mode_name(code):
    if 0 <= code < len(MODES):
        return MODES[code]
    return "?"


def valid_stop_char(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_" or ch == "-"


def parse_stop(text):
    """Validate a stop label: 1..15 ascii alphanumeric, dash or underscore."""
    if not text or len(text) > MAX_STOP_LEN:
        return None
    for ch in text:
        if not valid_stop_char(ch):
            return None
    return text
