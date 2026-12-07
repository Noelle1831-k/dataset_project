"""Tokenizing and scalar validation helpers for the SecureCam line protocol."""

ID_MAX_LEN = 32
INT_ABS_LIMIT = 1000000000
ID_PUNCT = "_-:"

COMMAND_KINDS = ("CAM_ADD", "CAM_UPDATE", "CAM_DEL", "EVENT", "QUERY", "RANK", "STATS", "UNDO")
EVENT_KINDS = ("MOTION", "TAMPER", "BREACH", "AUTH", "OFFLINE")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.split()


def is_valid_id(text):
    """Accept short alphanumeric tokens with a few safe punctuation characters."""
    if text is None:
        return False
    n = len(text)
    if n == 0 or n > ID_MAX_LEN:
        return False
    i = 0
    while i < n:
        ch = text[i]
        if ch.isascii() and ch.isalnum():
            i += 1
            continue
        if ch in ID_PUNCT:
            i += 1
            continue
        return False
    return True


def is_valid_kind(text):
    """Event kind keywords are uppercase and drawn from a fixed vocabulary."""
    if text is None:
        return False
    for kind in EVENT_KINDS:
        if text == kind:
            return True
    return False


def parse_int(text):
    """Parse an optionally signed decimal integer without any locale surprises."""
    if text is None or len(text) == 0:
        return (False, 0)
    start = 0
    sign = 1
    head = text[0]
    if head == "-":
        sign = -1
        start = 1
    elif head == "+":
        start = 1
    if start >= len(text):
        return (False, 0)
    value = 0
    while start < len(text):
        ch = text[start]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > INT_ABS_LIMIT:
            return (False, 0)
        start += 1
    return (True, sign * value)


def in_range(value, low, high):
    """Inclusive integer range guard used by every numeric field."""
    return low <= value and value <= high


def parse_bounded(text, low, high):
    """Return (code, value) where code is None on success or an error token."""
    ok, value = parse_int(text)
    if not ok:
        return ("ERR BAD_INT", 0)
    if not in_range(value, low, high):
        return ("ERR RANGE", 0)
    return (None, value)
