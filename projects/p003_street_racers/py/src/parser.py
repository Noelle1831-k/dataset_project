"""Tokenizing and validation helpers for the Street Racers line protocol."""

MAX_NAME = 16
VALID_STATUS = ("RACING", "FINISHED", "BUSTED", "ANY")


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text, lo, hi):
    """Parse a base-10 integer inside [lo, hi]; return None when invalid."""
    if text is None or text == "":
        return None
    body = text
    negative = False
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        negative = True
        body = body[1:]
    if body == "" or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body)
    if negative:
        value = -value
    if value < lo or value > hi:
        return None
    return value


def parse_name(text):
    if text is None or len(text) < 1 or len(text) > MAX_NAME:
        return None
    for ch in text:
        if ch.isalpha() and ch.isascii():
            continue
        if ch.isdigit() and ch.isascii():
            continue
        if ch == "_":
            continue
        return None
    return text


def parse_flag(text):
    if text == "0":
        return 0
    if text == "1":
        return 1
    return None


def parse_status(text):
    if text is None:
        return "ANY"
    upper = text.upper()
    if upper in VALID_STATUS:
        return upper
    return None


def arity(parts, expected):
    return len(parts) == expected


def arity_between(parts, low, high):
    return low <= len(parts) <= high
