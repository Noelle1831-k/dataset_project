import re

_ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_-]*$")


def tokenize(line):
    return line.strip().split()


def valid_id(token):
    if token is None or len(token) > 31:
        return False
    return _ID_PATTERN.match(token) is not None


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        raise ValueError("RANGE")
    text = token
    sign = 1
    if text[0] == "+" or text[0] == "-":
        if text[0] == "-":
            sign = -1
        text = text[1:]
    if len(text) == 0 or not text.isdigit():
        raise ValueError("RANGE")
    value = sign * int(text)
    if value < low or value > high:
        raise ValueError("RANGE")
    return value


def split_args(tokens, expected):
    if len(tokens) != expected:
        raise ValueError("ARGS")
    return tokens[1:]


def require_id(token):
    if not valid_id(token):
        raise ValueError("ID")
    return token
