"""Tokenizer and scalar validators for the journey protocol."""

KINDS = ("landmark", "museum", "festival", "event")
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
COUNTRY_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-"


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    parts = []
    for token in stripped.split(" "):
        if token:
            parts.append(token)
    return parts


def parse_int(token, low, high):
    if len(token) == 0 or len(token) > 12:
        return None
    if token[0] == "+":
        token = token[1:]
    if not token:
        return None
    digits = "0123456789"
    for ch in token:
        if ch not in digits:
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def valid_country(token):
    if len(token) < 1 or len(token) > 12:
        return False
    for ch in token:
        if ch not in COUNTRY_CHARS:
            return False
    return True


def valid_kind(token):
    return token in KINDS
