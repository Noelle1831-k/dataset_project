"""Strict line, integer and command-argument parsing helpers."""

MAX_INT = 1000000000


def trim(text):
    return text.strip()


def split_line(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value > MAX_INT or value < -MAX_INT:
        return None
    return value


def parse_positive(token, limit=1000000):
    value = parse_int(token)
    if value is None or value <= 0 or value > limit:
        return None
    return value


def parse_count(token, default_value, limit=100):
    if token is None:
        return default_value
    value = parse_int(token)
    if value is None or value < 1 or value > limit:
        return None
    return value
