"""Strict tokens and scalar validators shared by the command handlers."""

MAX_ID = 16
MAX_LANG = 8
MAX_TEXT = 80


def tokenize(line):
    body = line.strip()
    if not body:
        return []
    return body.split()


def valid_id(value):
    if not value or len(value) > MAX_ID:
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def valid_lang(value):
    if len(value) < 2 or len(value) > MAX_LANG:
        return False
    for ch in value:
        if ch < "a" or ch > "z":
            return False
    return True


def valid_text(value):
    if not value or len(value) > MAX_TEXT:
        return False
    for ch in value:
        if ord(ch) < 32 or ord(ch) > 126:
            return False
    return True


def parse_text(tokens, start):
    if len(tokens) <= start:
        return None
    value = " ".join(tokens[start:])
    if not valid_text(value):
        return None
    return value


def parse_uint(token, low, high):
    if not token or not token.isascii() or not token.isdigit():
        return "ARG", None
    value = int(token)
    if value < low or value > high:
        return "RANGE", None
    return None, value


def fail(code, detail=None):
    if detail is None:
        return "ERR " + code
    return "ERR " + code + " " + detail
