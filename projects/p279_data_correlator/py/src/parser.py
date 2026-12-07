"""Strict tokenizer and scalar parsers shared by all Data Correlator modules."""

MAX_COORD = 100
MAX_NAME = 24

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_EXISTS = "ERR EXISTS"
ERR_NO_DS = "ERR NO_DS"
ERR_FULL = "ERR FULL"
ERR_RANGE = "ERR RANGE"
ERR_SMALL = "ERR SMALL"
ERR_DEGENERATE = "ERR DEGENERATE"
ERR_EMPTY = "ERR EMPTY"
ERR_LIMIT = "ERR LIMIT"
ERR_UNKNOWN = "ERR UNKNOWN"


def tokenize(line):
    return line.split()


def parse_number(text):
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def parse_coord(text):
    value = parse_number(text)
    if value is None or value < -MAX_COORD or value > MAX_COORD:
        return None
    return value


def parse_positive(text, lo, hi):
    value = parse_number(text)
    if value is None or value < lo or value > hi:
        return None
    return value


def valid_name(text):
    if text is None:
        return False
    size = len(text)
    if size == 0 or size > MAX_NAME:
        return False
    for ch in text:
        low = "a" <= ch <= "z"
        up = "A" <= ch <= "Z"
        dig = "0" <= ch <= "9"
        if not (low or up or dig or ch == "_"):
            return False
    return True
