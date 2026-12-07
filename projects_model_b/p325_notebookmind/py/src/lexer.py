"""NotebookMind line lexer: token decoding, type guards and bound checks."""

DIGITS = "0123456789"
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")

ID_MAX = 16
LABEL_MAX = 24
TOOLS = ("mind", "flow", "diagram")
COLORS = ("red", "orange", "amber", "green", "teal", "blue", "indigo", "violet", "gray")
WEIGHT_MIN = 0
WEIGHT_MAX = 1000
ORDER_MIN = 0
ORDER_MAX = 999
LIMIT_MIN = 1
LIMIT_MAX = 64
BOARD_K_MAX = 32
SNAPSHOT_DEPTH = 96
NB_CAP = 32
PAGE_CAP = 128
IDEA_CAP = 512


def tokenize(line):
    """Split one command line into a verb and its key=value fields."""
    words = line.split()
    if not words:
        return "", []
    verb = words[0].upper()
    fields = []
    for word in words[1:]:
        if "=" not in word:
            return "", []
        key, _, value = word.partition("=")
        if not key or not value or not key.isascii():
            return "", []
        fields.append((key.lower(), value))
    return verb, fields


def gather(fields, allowed):
    """Fold a field list into a dict, rejecting duplicate or unknown keys."""
    out = {}
    for key, value in fields:
        if key in out or key not in allowed:
            return None
        out[key] = value
    return out


def parse_int(text):
    """Decode a strict base-10 integer; None when the token is malformed."""
    if not text:
        return None
    negative = text[0] == "-"
    body = text[1:] if negative else text
    if not body or len(body) > 9:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    value = int(body)
    return -value if negative else value


def valid_id(text):
    """Identifier tokens stay short and alphanumeric with `_` or `-`."""
    if not text or len(text) > ID_MAX:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def valid_label(text):
    """Labels share the identifier alphabet but allow a longer run."""
    if not text or len(text) > LABEL_MAX:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def in_range(value, low, high):
    """Inclusive numeric window check."""
    return value is not None and low <= value <= high
