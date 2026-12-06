"""Strict tokenizer and integer validation helpers for the art renderer CLI."""

ID_MAX_LEN = 24
INT_MAX_DIGITS = 9


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_ascii_alnum(ch):
    if ch >= "0" and ch <= "9":
        return True
    if ch >= "a" and ch <= "z":
        return True
    if ch >= "A" and ch <= "Z":
        return True
    return False


def is_valid_id(tok):
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > ID_MAX_LEN:
        return False
    if not is_ascii_alnum(tok[0]):
        return False
    for ch in tok:
        if is_ascii_alnum(ch):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(tok):
    if tok is None or len(tok) == 0:
        return None
    negative = tok[0] == "-"
    body = tok[1:] if negative else tok
    if len(body) == 0 or len(body) > INT_MAX_DIGITS:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body)
    if negative:
        return -value
    return value


def parse_in_range(tok, low, high):
    value = parse_int(tok)
    if value is None:
        return "SYNTAX", None
    if value < low or value > high:
        return "RANGE", None
    return None, value


def match_enum(tok, allowed):
    if tok is None:
        return None
    upper = tok.upper()
    for name in allowed:
        if upper == name:
            return name
    return None


def trunc_div(numerator, denominator):
    if denominator == 0:
        return 0
    if numerator < 0:
        return -((-numerator) // denominator)
    return numerator // denominator


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
