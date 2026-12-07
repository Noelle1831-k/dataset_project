"""Line tokenizer and scalar parsers for the restaurant CLI."""

MAX_NAME = 16


def tokenize(line):
    return line.split()


def parse_int(tok):
    if tok is None or tok == "":
        return None
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2147483647:
            return None
    return sign * value


def parse_name(tok):
    if tok is None or len(tok) == 0 or len(tok) > MAX_NAME:
        return None
    for ch in tok:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ch == "_"):
            return None
    return tok


def arity(tokens, expect):
    return len(tokens) == expect
