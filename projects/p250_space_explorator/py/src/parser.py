"""Token and value parsing helpers for the space explorator CLI."""

VALID_TYPES = ("planet", "moon", "dwarf", "asteroid", "comet")
VALID_FIELDS = ("name", "type", "dist", "radius", "moons")
RANK_FIELDS = ("score", "dist", "radius", "moons")


def split_tokens(line):
    return line.strip().split()


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    sign = 1
    index = 0
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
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
        index += 1
    if digits == 0:
        return None
    return sign * value


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(text):
    if len(text) < 1 or len(text) > 16:
        return False
    first = text[0]
    if first < "a" or first > "z":
        return False
    for ch in text[1:]:
        if (ch >= "a" and ch <= "z") or (ch >= "0" and ch <= "9") or ch == "_":
            continue
        return False
    return True


def valid_name(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if (ch >= "a" and ch <= "z") or (ch >= "A" and ch <= "Z"):
            continue
        if (ch >= "0" and ch <= "9") or ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_type(text):
    return text in VALID_TYPES


def valid_field(text):
    return text in VALID_FIELDS
