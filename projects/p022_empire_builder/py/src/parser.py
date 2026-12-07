"""Tokenizing and strict integer argument parsing helpers."""

MAX_RESOURCE = 1000000000
MAX_COUNT = 1000
MAX_GARRISON = 1000000
MAX_TICKS = 1000

DIGITS = "0123456789"
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")


def tokenize(line):
    return line.strip().split()


def parse_int(tok):
    if tok is None or tok == "":
        return None
    sign = 1
    start = 0
    if tok[0] == "-":
        sign = -1
        start = 1
    elif tok[0] == "+":
        start = 1
    if start >= len(tok):
        return None
    for i in range(start, len(tok)):
        if tok[i] not in DIGITS:
            return None
    return sign * int(tok[start:])


def parse_bounded(tok, low, high):
    value = parse_int(tok)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_name(tok):
    if tok is None or len(tok) == 0 or len(tok) > 16:
        return None
    for ch in tok:
        if ch not in NAME_CHARS:
            return None
    return tok


def arity(toks, expected):
    return len(toks) == expected
