"""Tokenizer and strict argument validators for the Ultra Blaster engine."""

MAX_ID_LEN = 16
MAX_ARG = 1000000
SECTOR_MIN = 2
SECTOR_MAX = 64


def tokenize(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def parse_uint(text):
    if text is None or text == "":
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value > MAX_ARG:
        return None
    return value


def parse_signed(text):
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body) * sign
    if value > MAX_ARG or value < -MAX_ARG:
        return None
    return value


def parse_id(text):
    if text is None:
        return None
    size = len(text)
    if size < 1 or size > MAX_ID_LEN:
        return None
    for ch in text:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return None
    return text


def parse_sector(text):
    value = parse_uint(text)
    if value is None or value < SECTOR_MIN or value > SECTOR_MAX:
        return None
    return value


def bounded(text, low, high):
    value = parse_signed(text)
    if value is None or value < low or value > high:
        return None
    return value


def bounded_uint(text, low, high):
    value = parse_uint(text)
    if value is None or value < low or value > high:
        return None
    return value


def fail(code):
    return "ERR " + code
