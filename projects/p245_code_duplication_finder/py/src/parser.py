"""Strict line-protocol token and argument parsers."""

MAX_TOKENS = 12
MIN_TOKENS = 3
TOKEN_LEN = 16
FILE_LEN = 64


def split_fields(line):
    return line.strip().split()


def parse_int_range(text, low, high):
    if text is None or text == "":
        return (False, 0)
    sign = 1
    pos = 0
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        pos = 1
    if pos >= len(text) or len(text) - pos > 10:
        return (False, 0)
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > 2000000000:
            return (False, 0)
        pos += 1
    value *= sign
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def valid_name(text, limit):
    if text is None or len(text) < 1 or len(text) > limit:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./-"
    for ch in text:
        if ch not in allowed:
            return False
    return True


def valid_prefix(text):
    if text == "*":
        return True
    return valid_name(text, FILE_LEN)


def valid_token(text):
    if text == "" or len(text) > TOKEN_LEN:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
    for ch in text:
        if ch not in allowed:
            return False
    return True


def parse_tokens(raw):
    if raw is None or raw == "" or len(raw) > 240:
        return None
    parts = raw.split(",")
    if len(parts) < MIN_TOKENS or len(parts) > MAX_TOKENS:
        return None
    for part in parts:
        if not valid_token(part):
            return None
    return parts
