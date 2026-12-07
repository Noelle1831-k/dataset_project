"""Tokenizing and strict scalar parsing for the Drift Legends line protocol."""

INT_LIMIT = 2000000000


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(tok):
    if tok is None or tok == "":
        return None
    sign = 1
    index = 0
    if tok[0] == "-" or tok[0] == "+":
        if tok[0] == "-":
            sign = -1
        index = 1
    if index >= len(tok):
        return None
    value = 0
    while index < len(tok):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            value = INT_LIMIT
        index += 1
    return sign * value


def parse_ints(tokens):
    values = []
    for tok in tokens:
        parsed = parse_int(tok)
        if parsed is None:
            return None
        values.append(parsed)
    return values


def argc_ok(tokens, low, high):
    return low <= len(tokens) <= high


def in_range(value, low, high):
    return low <= value <= high


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
