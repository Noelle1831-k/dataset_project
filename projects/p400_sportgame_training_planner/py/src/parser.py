"""Lexical helpers: whitespace tokenizing, strict integer decoding, name checks."""

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_NOINIT = "ERR NOINIT"
ERR_NOTFOUND = "ERR NOTFOUND"
ERR_CAPACITY = "ERR CAPACITY"
ERR_NO_UNDO = "ERR NO_UNDO"

DIGITS = "0123456789"


def tokenize(line):
    """Split one input line into whitespace separated tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    """Decode a signed decimal token, returning None when it is not a number."""
    if token is None or not token:
        return None
    sign = 1
    body = token
    if token[0] == "-":
        sign = -1
        body = token[1:]
    elif token[0] == "+":
        body = token[1:]
    if not body:
        return None
    index = 0
    while index < len(body):
        if body[index] not in DIGITS:
            return None
        index += 1
    value = int(body)
    if sign < 0:
        value = -value
    return value


def parse_bounded(token, low, high):
    """Decode an integer that must live inside the inclusive range [low, high]."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    """Item identifiers are strictly positive and bounded."""
    return parse_bounded(token, 1, 1000000)


def parse_name(token, limit):
    """Names are short ASCII word tokens so every language agrees on bytes."""
    if token is None:
        return None
    if len(token) == 0 or len(token) > limit:
        return None
    index = 0
    while index < len(token):
        ch = token[index]
        if ch.isalpha() or ch in DIGITS or ch == "_" or ch == "-":
            index += 1
            continue
        return None
    return token


def arity(tokens, expected):
    """Exact argument count check, used before any domain validation."""
    return len(tokens) == expected
