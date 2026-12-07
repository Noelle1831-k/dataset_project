"""Strict token and integer parsing shared by the command router."""

OWNERS = ("P1", "A1", "A2")
TERRAINS = ("PLAIN", "FOREST", "COAST", "MOUNTAIN")
INT_LIMIT = 1000000000


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if text is None or text == "":
        return None
    start = 0
    sign = 1
    if text[0] == "+" or text[0] == "-":
        if text[0] == "-":
            sign = -1
        start = 1
    if start >= len(text):
        return None
    value = 0
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
    return sign * value


def arg_count(tokens, expected):
    return len(tokens) == expected


def owner_exists(name):
    return name in OWNERS


def terrain_exists(name):
    return name in TERRAINS


def terrain_bonus(name):
    if name == "MOUNTAIN":
        return 5
    if name == "FOREST":
        return 3
    if name == "COAST":
        return 2
    if name == "PLAIN":
        return 1
    return 0


def csv_ids(values):
    return ",".join(str(value) for value in values)


def valid_limit(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value
