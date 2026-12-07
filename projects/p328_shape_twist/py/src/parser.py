"""Tokenizing and primitive validation helpers for the Shape Twist engine."""

MIN_INT = -1000000
MAX_INT = 1000000
MAX_ID_LEN = 16


def split_tokens(line):
    tokens = []
    current = ""
    for ch in line:
        if ch in " \t\r\n":
            if current:
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current:
        tokens.append(current)
    return tokens


def parse_int(token):
    if not token:
        return None
    text = token
    sign = 1
    index = 0
    if text[0] == "-":
        sign = -1
        index = 1
    if index >= len(text):
        return None
    value = 0
    digits = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        if digits > 7:
            return None
        index += 1
    value = value * sign
    if value < MIN_INT or value > MAX_INT:
        return None
    return value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if not token or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if "A" <= ch <= "Z":
            continue
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_kind(token):
    text = token.upper()
    if len(text) != 1:
        return None
    if text == "S" or text == "T" or text == "C":
        return text
    return None


def parse_mask(token):
    text = token.upper()
    for name in ("FULL", "RING", "DIAG", "CORNER", "HALF"):
        if text == name:
            return name
    return None


def parse_rect(tokens, start, width, height):
    if len(tokens) < start + 4:
        return None
    values = []
    for offset in range(4):
        value = parse_bounded(tokens[start + offset], 0, 1000000)
        if value is None:
            return None
        values.append(value)
    x1, y1, x2, y2 = values
    if x1 > x2 or y1 > y2:
        return None
    if x2 >= width or y2 >= height:
        return None
    return (x1, y1, x2, y2)
