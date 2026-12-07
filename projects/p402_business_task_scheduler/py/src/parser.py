"""Line tokenizing plus strict integer and word validation helpers."""

INT_MIN = -1000000
INT_MAX = 1000000000


def split_line(line):
    return line.strip().split()


def parse_int(text):
    if text is None or len(text) == 0 or len(text) > 12:
        return None
    index = 0
    sign = 1
    if text[0] == '-':
        sign = -1
        index = 1
    elif text[0] == '+':
        index = 1
    if index >= len(text):
        return None
    digits = 0
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < '0' or ch > '9':
            return None
        value = value * 10 + (ord(ch) - 48)
        digits = digits + 1
        index = index + 1
    if digits == 0:
        return None
    value = sign * value
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def parse_domain(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, "ERR SYNTAX"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def is_word(text, limit=32):
    if text is None or len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        code = ord(ch)
        alpha = 65 <= code <= 90 or 97 <= code <= 122
        digit = 48 <= code <= 57
        if alpha or digit or ch == '_' or ch == '-':
            continue
        return False
    return True


def parse_status(text):
    word = text.upper()
    if word == "ALL":
        return "ALL"
    if word == "OPEN":
        return "OPEN"
    if word == "ACTIVE":
        return "ACTIVE"
    if word == "DONE":
        return "DONE"
    return None
