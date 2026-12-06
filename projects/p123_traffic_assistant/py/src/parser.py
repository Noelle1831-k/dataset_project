"""Token parsing and validation for the traffic protocol."""

MAX_ID_LEN = 20
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def split_line(line):
    text = line.strip()
    if not text:
        return None
    return text.split()


def parse_int(token):
    if not token:
        return None
    body = token
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_uint(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if not token or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def parse_command(line):
    tokens = split_line(line)
    if tokens is None:
        return None
    command = tokens[0].upper()
    return command, tokens[1:]


def exact_args(args, count):
    return len(args) == count
