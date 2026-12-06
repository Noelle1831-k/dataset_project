"""Tokenizer and primitive validation helpers for the revenue CLI."""

MAX_MAGNITUDE = 9000000000000000
MAX_ID_LEN = 24
CATEGORIES = ("other", "product", "service", "subscription")


def tokenize(line):
    """Split one raw input line into whitespace-free tokens."""
    return line.split()


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def is_id_char(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    if is_ascii_digit(ch):
        return True
    return ch == "_"


def valid_id(text):
    """Entity identifiers allow ASCII letters, digits and underscores."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not is_id_char(ch):
            return False
    return True


def parse_int(text):
    """Parse an optionally signed integer with a bounded magnitude."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or len(body) > 16:
        return None
    for ch in body:
        if not is_ascii_digit(ch):
            return None
    value = int(text)
    if value > MAX_MAGNITUDE or value < -MAX_MAGNITUDE:
        return None
    return value


def parse_non_negative(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def valid_category(text):
    return text in CATEGORIES


def command_of(tokens):
    """Return the upper-cased command word, or an empty string."""
    if not tokens:
        return ""
    return tokens[0].upper()
