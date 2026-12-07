"""Token, integer and domain-token parsing helpers."""

MAX_PARSE = 10 ** 15
CAT_ALPHABET = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    return line.strip().split()


def is_blank(line):
    return len(line.strip()) == 0


def parse_int(text):
    if text is None or len(text) == 0 or len(text) > 18:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
    if value > MAX_PARSE:
        return None
    return value


def parse_kind(text):
    if text == "I":
        return "I"
    if text == "E":
        return "E"
    return None


def valid_cat(text):
    if text is None or len(text) < 1 or len(text) > 15:
        return False
    if text == "ALL":
        return False
    for ch in text:
        if ch not in CAT_ALPHABET:
            return False
    return True


def valid_id(value):
    return value is not None and 1 <= value <= 1000000000


def valid_amount(value):
    return value is not None and 1 <= value <= 1000000000


def valid_day(value):
    return value is not None and 1 <= value <= 366


def valid_limit(value):
    return value is not None and 1 <= value <= 1000000000
