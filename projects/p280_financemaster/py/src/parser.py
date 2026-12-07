"""Line tokenising and strict integer parsing for FinanceMaster."""

MAX_INT = 10 ** 15


def split_tokens(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    if not text:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_INT:
            return None
    return sign * value


def parse_nonneg(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def command_of(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()


def arity(tokens, expected):
    return len(tokens) - 1 == expected


def normalize_name(text):
    return text.upper()
