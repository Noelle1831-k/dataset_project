"""Tokenizing and strict scalar parsing for the sanctuary CLI."""

SPECIES = ("deer", "fox", "owl", "otter", "bear", "heron")
ZONES = ("A", "B", "C", "D")


def tokenize(line):
    tokens = []
    current = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r":
            if current:
                tokens.append("".join(current))
                current = []
        else:
            current.append(ch)
    if current:
        tokens.append("".join(current))
    return tokens


def parse_int(token):
    if token is None or token == "":
        return None
    index = 0
    sign = 1
    if token[0] == "+" or token[0] == "-":
        sign = -1 if token[0] == "-" else 1
        index = 1
        if index >= len(token):
            return None
    value = 0
    digits = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        if value > 1000000:
            return None
        index += 1
    if digits == 0:
        return None
    return sign * value


def is_ascii_letter(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return False
    if not is_ascii_letter(token[0]):
        return False
    for ch in token:
        if not (is_ascii_letter(ch) or is_ascii_digit(ch) or ch == "_"):
            return False
    return True


def parse_species(token):
    for name in SPECIES:
        if token == name:
            return name
    return None


def parse_zone(token):
    for zone in ZONES:
        if token == zone:
            return zone
    return None


def parse_range(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value
