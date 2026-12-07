"""Tokenizer and scalar validation helpers for the ScheduleSmart engine."""

MAX_ID_LEN = 12
MAX_NAME_LEN = 24
INT_LIMIT = 2147483647


def split_tokens(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def parse_int(text):
    if text is None or text == "":
        return None
    index = 0
    sign = 1
    head = text[0]
    if head == "-":
        sign = -1
        index = 1
    elif head == "+":
        index = 1
    digits = 0
    value = 0
    while index < len(text):
        char = text[index]
        if char < "0" or char > "9":
            return None
        value = value * 10 + (ord(char) - ord("0"))
        if value > INT_LIMIT:
            return None
        digits += 1
        index += 1
    if digits == 0:
        return None
    return sign * value


def is_lower_letter(char):
    return "a" <= char <= "z"


def is_digit_char(char):
    return "0" <= char <= "9"


def is_letter(char):
    low = "a" <= char <= "z"
    up = "A" <= char <= "Z"
    return low or up


def is_valid_id(text):
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    if not is_lower_letter(text[0]):
        return False
    for char in text:
        if not (is_lower_letter(char) or is_digit_char(char) or char == "_"):
            return False
    return True


def is_valid_name(text):
    if len(text) < 1 or len(text) > MAX_NAME_LEN:
        return False
    for char in text:
        if is_letter(char) or is_digit_char(char) or char == "_" or char == "-":
            continue
        return False
    return True


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
