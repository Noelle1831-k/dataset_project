"""Token and primitive argument parsing for the invasion engine."""

import re

INTEGER_TEXT = re.compile(r"^[+-]?[0-9]+$")


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high):
    if token is None or INTEGER_TEXT.match(token) is None:
        return None
    value = int(token, 10)
    if value < low or value > high:
        return None
    return value


def parse_power(token):
    value = parse_int(token, 1, 1000)
    return value


def valid_id(token):
    if not token or len(token) > 16:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def expect_argc(tokens, count):
    if len(tokens) != count:
        return False
    return True


def command_name(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()


def range_pair(first, second):
    low = parse_int(first, 0, 100)
    high = parse_int(second, 0, 100)
    if low is None or high is None:
        return None
    if low > high:
        return None
    return (low, high)
