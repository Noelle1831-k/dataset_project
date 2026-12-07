"""Tokenizer and strict integer/name argument parsers for the CLI protocol."""

NAME_LIMIT = 16
IDX_LIMIT = 1000
VAL_LIMIT = 500
SAMPLE_CAP = 50
HISTORY_CAP = 32


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def normalize_command(token):
    return token.upper()


def is_name(text):
    if len(text) == 0 or len(text) > NAME_LIMIT:
        return False
    first = text[0]
    if not (("a" <= first <= "z") or ("A" <= first <= "Z") or first == "_"):
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def scan_integer(text, limit):
    """Parse an optional-sign decimal integer bounded by +-limit."""
    if len(text) == 0 or len(text) > 8:
        return None
    pos = 0
    negative = False
    if text[0] == "-" or text[0] == "+":
        negative = text[0] == "-"
        pos = 1
    if pos == len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > limit:
            return None
        pos += 1
    if negative:
        value = -value
    return value


def parse_index(text):
    value = scan_integer(text, IDX_LIMIT - 1)
    if value is None or value < 0:
        return None
    return value


def parse_value(text):
    return scan_integer(text, VAL_LIMIT)


def parse_positive(text, maximum):
    value = scan_integer(text, maximum)
    if value is None or value <= 0:
        return None
    return value
