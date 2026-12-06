import re


class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return re.split(r"\s+", text)


def parse_int(text):
    if not re.fullmatch(r"-?\d+", text):
        raise ParseError("ARG")
    try:
        return int(text)
    except ValueError:
        raise ParseError("ARG")


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value < low or value > high:
        raise ParseError("ARG")
    return value


def parse_positive(text, high=1000000000):
    return parse_bounded(text, 1, high)


def require_count(tokens, expected):
    if len(tokens) != expected:
        raise ParseError("SYNTAX")


def valid_name(name):
    if len(name) < 1 or len(name) > 20:
        return False
    for ch in name:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_racer_id(text):
    return parse_positive(text, 1000000)
