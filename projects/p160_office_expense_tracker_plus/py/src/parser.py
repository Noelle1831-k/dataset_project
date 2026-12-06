"""Token and integer parsing helpers for the expense tracker CLI."""

MAX_TOKEN_LEN = 16
MAX_INT_LEN = 12


def token_ok(text):
    if len(text) < 1 or len(text) > MAX_TOKEN_LEN:
        return False
    for ch in text:
        code = ord(ch)
        if 48 <= code <= 57:
            continue
        if 65 <= code <= 90:
            continue
        if 97 <= code <= 122:
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def as_int(text):
    if len(text) < 1 or len(text) > MAX_INT_LEN:
        return None
    index = 0
    negative = False
    if text[0] == "-":
        negative = True
        index = 1
        if len(text) == 1:
            return None
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        index += 1
    if negative:
        value = -value
    return value


def parse_line(line):
    return line.strip().split()


def in_range(value, low, high):
    return value is not None and value >= low and value <= high
