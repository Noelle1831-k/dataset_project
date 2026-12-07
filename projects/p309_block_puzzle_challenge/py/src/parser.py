"""Line tokenizer and strict integer parsing helpers."""

MAX_ABS_INT = 1000000000
MIN_SIZE = 6
MAX_SIZE = 10


def split_tokens(line):
    tokens = []
    for raw in line.strip().split():
        if raw != "":
            tokens.append(raw)
    return tokens


def parse_int(token):
    if not isinstance(token, str):
        return None
    body = token
    sign = 1
    if len(body) > 0 and (body[0] == "+" or body[0] == "-"):
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if len(body) == 0:
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_ABS_INT:
            return None
    value = sign * value
    if value < -MAX_ABS_INT or value > MAX_ABS_INT:
        return None
    return value


def valid_size(value):
    return value is not None and value >= MIN_SIZE and value <= MAX_SIZE


def read_command(line):
    tokens = split_tokens(line)
    if len(tokens) == 0:
        return None, []
    return tokens[0].upper(), tokens[1:]
