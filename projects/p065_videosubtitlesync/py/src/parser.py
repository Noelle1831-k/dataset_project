"""Tokenizer and strict integer argument parsing helpers."""

MAX_TOKEN_LEN = 64


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    parts = stripped.split()
    if len(parts) > 6:
        return None
    for token in parts:
        if len(token) > MAX_TOKEN_LEN:
            return None
    return parts


def parse_int(token):
    """Parse an optionally signed decimal integer without float drift."""
    if not token:
        return None
    body = token
    negative = False
    if token[0] == '-':
        negative = True
        body = token[1:]
        if not body:
            return None
    if len(body) > 12:
        return None
    total = 0
    for ch in body:
        if ch < '0' or ch > '9':
            return None
        total = total * 10 + (ord(ch) - 48)
    if negative:
        total = -total
    return total


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_ident(token):
    if not token or len(token) > 32:
        return None
    for ch in token:
        ok = ('a' <= ch <= 'z') or ('A' <= ch <= 'Z') or ('0' <= ch <= '9') or ch == '_' or ch == '-'
        if not ok:
            return None
    return token


def arity(parts, expected):
    if parts is None:
        return False
    return len(parts) == expected
