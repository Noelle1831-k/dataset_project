"""Line tokenizer and integer / name validation helpers."""

MAX_INT_DIGITS = 12
MIN_NAME_LEN = 1
MAX_NAME_LEN = 16


def tokenize(line):
    """Split a protocol line on arbitrary runs of whitespace."""
    return line.split()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_name_char(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    return is_digit(ch) or ch == "_"


def parse_int(text):
    """Strict signed integer parser; None when the token is not a plain integer."""
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    digits = 0
    index = start
    while index < len(text):
        if not is_digit(text[index]):
            return None
        digits += 1
        index += 1
    if digits > MAX_INT_DIGITS:
        return None
    sign = -1 if text[0] == "-" else 1
    magnitude = int(text[start:])
    return sign * magnitude


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_name(text):
    if text is None or len(text) < MIN_NAME_LEN or len(text) > MAX_NAME_LEN:
        return False
    for ch in text:
        if not is_name_char(ch):
            return False
    return True


def upper(text):
    return text.upper()


def same_name(left, right):
    return upper(left) == upper(right)
