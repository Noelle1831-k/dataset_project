"""Tokenizer and primitive validation helpers."""

MAX_TOKEN = 64


def split_fields(line):
    return line.strip().split()


def is_token(value):
    if value is None or len(value) < 1 or len(value) > MAX_TOKEN:
        return False
    for ch in value:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start >= len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(token, 10)
    if value < low or value > high:
        return None
    return value


def has_count(tokens, expected):
    return len(tokens) == expected


def require_token(token):
    return token if is_token(token) else None
